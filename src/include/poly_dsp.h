#ifndef POLY_DSP_H
#define POLY_DSP_H

#include "poly_types.h"

// DSP Block/Node interface
typedef struct poly_dsp_node_t poly_dsp_node_t;

/**
 * @brief Process function pointer type.
 * @param node Self pointer
 * @param inputs Array of input buffers (pointers to float arrays)
 * @param outputs Array of output buffers (pointers to float arrays)
 * @param frames Number of frames to process
 */
typedef void (*poly_dsp_process_fn)(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
);

// Base structure/Common header for all nodes
struct poly_dsp_node_t {
    poly_dsp_process_fn process;
    poly_uint_t num_inputs;
    poly_uint_t num_outputs;
    void* internal_state; // Specific data for the node implementation
};

#endif // POLY_DSP_H
