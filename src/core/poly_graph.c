#include "poly_graph.h"
#include "poly_ringbuffer.h"
#include "poly_commands.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_IOS 8
#define COMMAND_QUEUE_SIZE 1024 // Capacity for pending commands

// Wrapper holds the DSP node and connection buffers
struct poly_node_wrapper_t {
    poly_dsp_node_t* node;
    const poly_sample_t* input_ptrs[MAX_IOS];
    poly_sample_t* output_ptrs[MAX_IOS];
    poly_sample_t* output_buffers[MAX_IOS];
    poly_uint_t in_degree; 
    struct {
        poly_node_wrapper_t* target;
    } edges[MAX_IOS * 4]; 
    poly_uint_t edge_count;
};

struct poly_graph_t {
    poly_node_wrapper_t** nodes;
    poly_uint_t node_count;
    poly_uint_t max_nodes;
    poly_uint_t sample_rate;
    
    // Execution list
    poly_node_wrapper_t** sorted_nodes;
    poly_uint_t sorted_count;
    
    // Zero buffer
    poly_sample_t* zero_buffer;
    poly_uint_t buffer_size_alloc;
    
    // Thread Safety
    poly_ringbuffer_t* command_queue;
};

poly_graph_t* poly_graph_create(poly_uint_t sample_rate, poly_uint_t max_nodes) {
    poly_graph_t* g = calloc(1, sizeof(poly_graph_t));
    if (!g) return NULL;
    
    g->nodes = calloc(max_nodes, sizeof(poly_node_wrapper_t*));
    g->sorted_nodes = calloc(max_nodes, sizeof(poly_node_wrapper_t*));
    g->max_nodes = max_nodes;
    g->sample_rate = sample_rate;
    
    g->buffer_size_alloc = 4096;
    g->zero_buffer = calloc(g->buffer_size_alloc, sizeof(poly_sample_t));
    
    // Create Command Queue
    // Ringbuffer holds generic bytes, so we store sizeof(poly_graph_command_t)
    g->command_queue = poly_ringbuffer_create(COMMAND_QUEUE_SIZE * sizeof(poly_graph_command_t));
    
    return g;
}

void poly_graph_destroy(poly_graph_t* g) {
    if (!g) return;
    
    if (g->command_queue) {
        poly_ringbuffer_destroy(g->command_queue);
    }
    
    for (poly_uint_t i = 0; i < g->node_count; ++i) {
        poly_node_wrapper_t* w = g->nodes[i];
        if (w) {
            for (poly_uint_t j = 0; j < MAX_IOS; ++j) {
                free(w->output_buffers[j]);
            }
            free(w);
        }
    }
    
    free(g->nodes);
    free(g->sorted_nodes);
    free(g->zero_buffer);
    free(g);
}

poly_node_wrapper_t* poly_graph_add_node(poly_graph_t* g, poly_dsp_node_t* node) {
    if (!g || !node || g->node_count >= g->max_nodes) return NULL;
    
    poly_node_wrapper_t* w = calloc(1, sizeof(poly_node_wrapper_t));
    w->node = node;
    
    // Initialize IO
    for (poly_uint_t i = 0; i < node->num_inputs; ++i) {
        // Default input to zero buffer
        w->input_ptrs[i] = g->zero_buffer; 
    }
    
    for (poly_uint_t i = 0; i < node->num_outputs; ++i) {
        w->output_buffers[i] = calloc(g->buffer_size_alloc, sizeof(poly_sample_t));
        w->output_ptrs[i] = w->output_buffers[i];
    }
    
    g->nodes[g->node_count++] = w;
    return w;
}

poly_result_t poly_graph_connect(
    poly_graph_t* g,
    poly_node_wrapper_t* src, poly_uint_t src_idx,
    poly_node_wrapper_t* dst, poly_uint_t dst_idx
) {
    if (!g || !src || !dst) return POLY_ERR_INVALID_ARGS;
    if (src_idx >= src->node->num_outputs) return POLY_ERR_INVALID_ARGS;
    if (dst_idx >= dst->node->num_inputs) return POLY_ERR_INVALID_ARGS;
    
    // 1. Link Buffers (Zero Copy)
    dst->input_ptrs[dst_idx] = src->output_buffers[src_idx];
    
    // 2. Add Edge for Sorting
    if (src->edge_count < (MAX_IOS * 4)) {
        src->edges[src->edge_count++].target = dst;
    }
    
    return POLY_OK;
}

poly_result_t poly_graph_compile(poly_graph_t* g) {
    if (!g) return POLY_ERR_INVALID_ARGS;
    
    // 1. Reset In-Degrees
    for (poly_uint_t i = 0; i < g->node_count; ++i) {
        g->nodes[i]->in_degree = 0;
    }
    
    // 2. Calculate In-Degrees
    for (poly_uint_t i = 0; i < g->node_count; ++i) {
        poly_node_wrapper_t* src = g->nodes[i];
        for (poly_uint_t e = 0; e < src->edge_count; ++e) {
            src->edges[e].target->in_degree++;
        }
    }
    
    // 3. Queue (using simple array as stack/queue) nodes with 0 in-degree
    poly_node_wrapper_t* queue[1024]; // Assuming max nodes < 1024 for queue
    poly_uint_t queue_start = 0;
    poly_uint_t queue_end = 0;
    
    for (poly_uint_t i = 0; i < g->node_count; ++i) {
        if (g->nodes[i]->in_degree == 0) {
            queue[queue_end++] = g->nodes[i];
        }
    }
    
    // 4. Kahn's Algorithm
    g->sorted_count = 0;
    while (queue_start < queue_end) {
        poly_node_wrapper_t* u = queue[queue_start++];
        
        // Add to sorted list
        g->sorted_nodes[g->sorted_count++] = u;
        
        // Decrease neighbors
        for (poly_uint_t e = 0; e < u->edge_count; ++e) {
            poly_node_wrapper_t* v = u->edges[e].target;
            v->in_degree--;
            if (v->in_degree == 0) {
                queue[queue_end++] = v;
            }
        }
    }
    
    // Cycle check
    if (g->sorted_count != g->node_count) {
        // Cycle detected!
        return POLY_ERR_FAIL; 
    }
    
    return POLY_OK;
}

// Helper to push connect command (exposed for C-API usage if we want thread safety)
void poly_graph_push_connect(poly_graph_t* g, void* src, poly_uint_t src_idx, void* dst, poly_uint_t dst_idx) {
    if (!g || !g->command_queue) return;
    poly_graph_command_t cmd;
    cmd.type = POLY_CMD_CONNECT;
    cmd.data.connect.src = src;
    cmd.data.connect.src_idx = src_idx;
    cmd.data.connect.dst = dst;
    cmd.data.connect.dst_idx = dst_idx;
    poly_ringbuffer_write(g->command_queue, (const char*)&cmd, sizeof(cmd));
}

void poly_graph_process(poly_graph_t* g, poly_uint_t frames) {
    if (!g) return;
    
    // 1. Process Command Queue (Thread Safe Mutation)
    poly_graph_command_t cmd;
    bool topology_changed = false;
    
    while (poly_ringbuffer_read(g->command_queue, (char*)&cmd, sizeof(cmd)) == sizeof(cmd)) {
        switch (cmd.type) {
            case POLY_CMD_CONNECT:
                // We access internal connect logic. 
                poly_graph_connect(g, 
                    (poly_node_wrapper_t*)cmd.data.connect.src, cmd.data.connect.src_idx, 
                    (poly_node_wrapper_t*)cmd.data.connect.dst, cmd.data.connect.dst_idx);
                topology_changed = true;
                break;
            default: break;
        }
    }
    
    if (topology_changed) {
        poly_graph_compile(g);
    }
    
    if (frames > g->buffer_size_alloc) frames = g->buffer_size_alloc;
    
    for (poly_uint_t i = 0; i < g->sorted_count; ++i) {
        poly_node_wrapper_t* w = g->sorted_nodes[i];
        if (w->node->process) {
            w->node->process(
                w->node,
                w->input_ptrs,
                w->output_ptrs,
                frames
            );
    }
}

void* poly_graph_get_node_state(poly_node_wrapper_t* w) {
    if (w && w->node) return w->node->internal_state;
    return NULL;
}

poly_sample_t* poly_graph_get_output_ptr(poly_node_wrapper_t* w, poly_uint_t idx) {
    if (w && idx < MAX_IOS) {
        return w->output_ptrs[idx];
    }
    return NULL;
}
