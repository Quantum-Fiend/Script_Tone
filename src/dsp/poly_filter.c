#include "poly_filter.h"
#include "poly_math.h"
#include <string.h>

// Recalculate biquad coefficients based on type, cutoff, Q
static void update_coeffs(poly_filter_t* flt) {
    float omega = POLY_TWO_PI * flt->cutoff / flt->sample_rate;
    float sn = sinf(omega);
    float cs = cosf(omega);
    float alpha = sn / (2.0f * flt->q);

    float a0 = 1.0f + alpha;

    switch (flt->type) {
        case POLY_FILTER_LP:
            flt->b0 = ((1.0f - cs) / 2.0f) / a0;
            flt->b1 = (1.0f - cs) / a0;
            flt->b2 = ((1.0f - cs) / 2.0f) / a0;
            flt->a1 = (-2.0f * cs) / a0;
            flt->a2 = (1.0f - alpha) / a0;
            break;
        case POLY_FILTER_HP:
            flt->b0 = ((1.0f + cs) / 2.0f) / a0;
            flt->b1 = -(1.0f + cs) / a0;
            flt->b2 = ((1.0f + cs) / 2.0f) / a0;
            flt->a1 = (-2.0f * cs) / a0;
            flt->a2 = (1.0f - alpha) / a0;
            break;
        case POLY_FILTER_BP:
            flt->b0 = (alpha) / a0;
            flt->b1 = 0.0f;
            flt->b2 = (-alpha) / a0;
            flt->a1 = (-2.0f * cs) / a0;
            flt->a2 = (1.0f - alpha) / a0;
            break;
        case POLY_FILTER_NOTCH:
            flt->b0 = 1.0f / a0;
            flt->b1 = (-2.0f * cs) / a0;
            flt->b2 = 1.0f / a0;
            flt->a1 = (-2.0f * cs) / a0;
            flt->a2 = (1.0f - alpha) / a0;
            break;
    }
}

poly_result_t poly_filter_init(poly_filter_t* flt, poly_sample_t sample_rate) {
    if (!flt || sample_rate <= 0) return POLY_ERR_INVALID_ARGS;

    flt->node.process = poly_filter_process;
    flt->node.num_inputs = 1;
    flt->node.num_outputs = 1;
    flt->node.internal_state = flt;

    flt->sample_rate = sample_rate;
    flt->z1 = 0.0f;
    flt->z2 = 0.0f;

    // Default to LP 1kHz
    poly_filter_set_params(flt, POLY_FILTER_LP, 1000.0f, 0.707f);

    return POLY_OK;
}

void poly_filter_set_params(poly_filter_t* flt, poly_filter_type_t type, poly_sample_t cutoff, poly_sample_t q) {
    if (!flt) return;
    flt->type = type;
    flt->cutoff = cutoff;
    flt->q = q;
    update_coeffs(flt);
}

void poly_filter_process(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
) {
    poly_filter_t* flt = (poly_filter_t*)node->internal_state;
    const poly_sample_t* in = inputs[0];
    poly_sample_t* out = outputs[0];

    // Cache coefficients
    float b0 = flt->b0;
    float b1 = flt->b1;
    float b2 = flt->b2;
    float a1 = flt->a1;
    float a2 = flt->a2;
    float z1 = flt->z1;
    float z2 = flt->z2;

    for (poly_uint_t i = 0; i < frames; ++i) {
        float x = in[i];
        float y = b0 * x + b1 * z1 + b2 * z2 - a1 * y /* wait, Direct Form I feedback? usually y = b0*x + z1, z1 = b1*x - a1*y + z2... */
        /* Let's use Direct Form II Transposed for stability */
        /* 
           y[n] = b0*x[n] + z1[n-1]
           z1[n] = b1*x[n] - a1*y[n] + z2[n-1]
           z2[n] = b2*x[n] - a2*y[n]
        */
        
        y = b0 * x + z1;
        z1 = b1 * x - a1 * y + z2;
        z2 = b2 * x - a2 * y;

        out[i] = y;
        
        // Denormal protection? 
        // if (fabsf(z1) < 1e-15) z1 = 0.0f;
    }

    flt->z1 = z1;
    flt->z2 = z2;
}
