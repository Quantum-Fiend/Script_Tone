#include "poly_c_api.h"
#include "poly_graph.h"
#include "poly_oscillator.h"
#include "poly_filter.h"
#include "poly_envelope.h"
#include <stdlib.h>

// Helper to extract internal node state from wrapper
// Note: In a real engine we might store the type in the wrapper to be safe.
// Here we assume the caller knows what they are doing (C-API safety level).

// -- Graph --

void* poly_create_graph(int sample_rate, int max_nodes) {
    return (void*)poly_graph_create((poly_uint_t)sample_rate, (poly_uint_t)max_nodes);
}

void poly_destroy_graph(void* graph_handle) {
    poly_graph_destroy((poly_graph_t*)graph_handle);
}

void poly_process_graph(void* graph_handle, int frames) {
    poly_graph_process((poly_graph_t*)graph_handle, (poly_uint_t)frames);
}

int poly_connect(void* graph_handle, void* src_node, int src_idx, void* dst_node, int dst_idx) {
    return (int)poly_graph_connect(
        (poly_graph_t*)graph_handle,
        (poly_node_wrapper_t*)src_node, (poly_uint_t)src_idx,
        (poly_node_wrapper_t*)dst_node, (poly_uint_t)dst_idx
    );
}

// -- Nodes --

void* poly_add_oscillator(void* graph_handle, float freq) {
    poly_graph_t* graph = (poly_graph_t*)graph_handle;
    
    // Allocate node memory (User/API owns the node memory, Graph owns the structure)
    // For this binding layer, we'll malloc the struct and let it leak if we don't track it, 
    // OR we rely on Graph to help. 
    // Phase 2 Graph didn't free the `poly_dsp_node_t* node` pointer, only validity.
    // For specific bindings, we usually attach the node struct to the wrapper or track it.
    // Let's malloc here. In generic usage, we'd need a registry.
    // LEAK WARNING: In this simple prototype, preventing leaks requires a 'destroy node' API or tracking.
    
    poly_oscillator_t* osc = malloc(sizeof(poly_oscillator_t));
    if (!osc) return NULL;
    
    poly_oscillator_init(osc, (poly_sample_t)graph->sample_rate);
    poly_oscillator_set_freq(osc, freq);
    
    poly_node_wrapper_t* w = poly_graph_add_node(graph, &osc->node);
    if (!w) {
        free(osc); // failed to add
        return NULL;
    }
    
    // We strictly return the Wrapper handle for connecting, 
    // BUT we need the Node pointer for setting params. 
    // The wrapper is opaque. We need a way to get back to the node state.
    // For this C-API, let's say the handle IS the wrapper, and we rely on internals to cast.
    // However, wrapper->node->internal_state IS the osc.
    // So we can get it back.
    
    // Limitation: We don't store the malloc'd 'osc' pointer anywhere for freeing later explicitly 
    // if graph_destroy doesn't free nodes.
    // poly_graph_destroy in Phase 2 docs said "Does not free underlying DSP nodes".
    // So we have a memory leak on shutdown unless we track these.
    // For this prototype phase, we accept the leak on shutdown.
    
    return (void*)w;
}

void* poly_add_filter(void* graph_handle, int type, float cutoff, float q) {
    poly_graph_t* graph = (poly_graph_t*)graph_handle;
    poly_filter_t* flt = malloc(sizeof(poly_filter_t));
    if (!flt) return NULL;
    
    poly_filter_init(flt, (poly_sample_t)graph->sample_rate);
    poly_filter_set_params(flt, (poly_filter_type_t)type, cutoff, q);
    
    poly_node_wrapper_t* w = poly_graph_add_node(graph, &flt->node);
    if (!w) {
        free(flt);
        return NULL;
    }
    return (void*)w;
}

void* poly_add_envelope(void* graph_handle, float a, float d, float s, float r) {
    poly_graph_t* graph = (poly_graph_t*)graph_handle;
    poly_envelope_t* env = malloc(sizeof(poly_envelope_t));
    if (!env) return NULL;
    
    poly_envelope_init(env, (poly_sample_t)graph->sample_rate);
    poly_envelope_set_adsr(env, a, d, s, r);
    
    poly_node_wrapper_t* w = poly_graph_add_node(graph, &env->node);
    if (!w) {
        free(env);
        return NULL;
    }
    return (void*)w;
}

// -- Params --
// WE NEED TO ACCESS INTERNAL STATE FROM WRAPPER
// poly_graph.c defines `struct poly_node_wrapper_t` inside the .c file (Opaque).
// We cannot access `wrapper->node` here without moving the struct definition to poly_graph.h 
// or adding a getter to poly_graph.h.
// Let's Add a getter to poly_graph.h? Or just move the struct?
// Moving the struct to header exposes internals but is easier for Phase 3.
// Alternatively, add `poly_graph_get_node(wrapper)` to `poly_graph.h`.

// I will assume I can update poly_graph.h/c to add `poly_graph_get_node_state`.
// For now, I'll DECLARE it here and update poly_graph.c in a moment.

extern void* poly_graph_get_node_state(poly_node_wrapper_t* wrapper); // New helper

void poly_osc_set_freq(void* node_handle, float freq) {
    poly_oscillator_t* osc = (poly_oscillator_t*)poly_graph_get_node_state((poly_node_wrapper_t*)node_handle);
    poly_oscillator_set_freq(osc, freq);
}

void poly_osc_set_type(void* node_handle, int type) {
    poly_oscillator_t* osc = (poly_oscillator_t*)poly_graph_get_node_state((poly_node_wrapper_t*)node_handle);
    poly_oscillator_set_type(osc, (poly_wave_type_t)type);
}

void poly_filter_set_params(void* node_handle, int type, float cutoff, float q) {
    poly_filter_t* flt = (poly_filter_t*)poly_graph_get_node_state((poly_node_wrapper_t*)node_handle);
    poly_filter_set_params(flt, (poly_filter_type_t)type, cutoff, q);
}

void poly_envelope_gate(void* node_handle, int gate_open) {
    poly_envelope_t* env = (poly_envelope_t*)poly_graph_get_node_state((poly_node_wrapper_t*)node_handle);
    poly_envelope_gate(env, (bool)gate_open);
}

float* poly_node_get_output_buffer(void* node_handle, int output_idx) {
    poly_node_wrapper_t* w = (poly_node_wrapper_t*)node_handle;
    if (!w || output_idx < 0 || output_idx >= 8) return NULL; // MAX_IOS hardcoded in graph.c as 8
    
    // We need to look at poly_graph.c internals again. 
    // Wrapper struct has `poly_sample_t* output_ptrs[MAX_IOS];`
    
    // We can't access `output_ptrs` directly if `poly_node_wrapper_t` is opaque in `poly_graph.h`.
    // It IS opaque. 
    // We need another helper in `poly_graph.c` or move the struct definition.
    // I previously added `poly_graph_get_node_state`. 
    // I should add `poly_graph_get_output_ptr(wrapper, idx)`.
    
    // For now, let's assume I add that helper in poly_graph.c
    extern float* poly_graph_get_output_ptr(poly_node_wrapper_t* w, int idx);
    return poly_graph_get_output_ptr(w, output_idx);
}

// Error Handling
static char g_last_error[256] = "No Error";

const char* poly_get_last_error() {
    return g_last_error;
}
