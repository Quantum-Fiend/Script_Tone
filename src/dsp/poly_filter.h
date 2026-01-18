#ifndef POLY_FILTER_H
#define POLY_FILTER_H

#include "poly_dsp.h"

typedef enum {
    POLY_FILTER_LP,
    POLY_FILTER_HP,
    POLY_FILTER_BP,
    POLY_FILTER_NOTCH
} poly_filter_type_t;

typedef struct {
    poly_dsp_node_t node;
    poly_filter_type_t type;
    
    poly_sample_t cutoff;
    poly_sample_t q;
    poly_sample_t sample_rate;

    // Coefficients
    float b0, b1, b2, a1, a2;
    // State
    float z1, z2;
} poly_filter_t;

poly_result_t poly_filter_init(poly_filter_t* flt, poly_sample_t sample_rate);
void poly_filter_set_params(poly_filter_t* flt, poly_filter_type_t type, poly_sample_t cutoff, poly_sample_t q);
void poly_filter_process(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
);

#endif // POLY_FILTER_H
