#include <stdlib.h>
#include <string.h>
#include "poly_plugin.h"

// Define Export Macro for Plugin
#ifdef _WIN32
    #define POLY_EXPORT __declspec(dllexport)
#else
    #define POLY_EXPORT __attribute__((visibility("default")))
#endif

typedef struct {
    poly_dsp_node_t node;
    poly_sample_t* delay_line;
    poly_uint_t state_size;
    poly_uint_t write_head;
    poly_sample_t feedback;
    poly_sample_t mix;
} simple_delay_t;

static void process_delay(poly_dsp_node_t* node, const poly_sample_t** inputs, poly_sample_t** outputs, poly_uint_t frames) {
    simple_delay_t* d = (simple_delay_t*)node->internal_state;
    const poly_sample_t* in = inputs[0];
    poly_sample_t* out = outputs[0];
    
    for (poly_uint_t i = 0; i < frames; ++i) {
        // Read from delay line
        poly_sample_t delayed = d->delay_line[d->write_head];
        
        // Write dry + wet to output
        out[i] = in[i] + delayed * d->mix;
        
        // Write input + feedback to delay line
        d->delay_line[d->write_head] = in[i] + delayed * d->feedback;
        
        // Advance and wrap
        d->write_head++;
        if (d->write_head >= d->state_size) {
            d->write_head = 0;
        }
    }
}

static poly_dsp_node_t* instantiate(poly_uint_t sample_rate) {
    simple_delay_t* d = malloc(sizeof(simple_delay_t));
    if (!d) return NULL;
    
    // 1 second delay buffer
    d->state_size = sample_rate; 
    d->delay_line = calloc(d->state_size, sizeof(poly_sample_t));
    d->write_head = 0;
    d->feedback = 0.5f;
    d->mix = 0.5f;
    
    d->node.process = process_delay;
    d->node.num_inputs = 1;
    d->node.num_outputs = 1;
    d->node.internal_state = d;
    
    return &d->node;
}

static void cleanup(poly_dsp_node_t* node) {
    if (node) {
        simple_delay_t* d = (simple_delay_t*)node->internal_state;
        free(d->delay_line);
        free(d);
    }
}

static const poly_plugin_desc_t desc = {
    .name = "Simple Delay",
    .version = "1.0.0",
    .author = "SonicForge Team",
    .num_inputs = 1,
    .num_outputs = 1,
    .abi_version = POLY_PLUGIN_ABI_VERSION
};

static const poly_plugin_interface_t iface = {
    .desc = &desc,
    .instantiate = instantiate,
    .cleanup = cleanup
};

POLY_EXPORT const poly_plugin_interface_t* poly_plugin_entry() {
    return &iface;
}
