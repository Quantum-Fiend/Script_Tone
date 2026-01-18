#include "poly_oscillator.h"
#include "poly_math.h"
#include <stdlib.h>

poly_result_t poly_oscillator_init(poly_oscillator_t* osc, poly_sample_t sample_rate) {
    if (!osc || sample_rate <= 0) return POLY_ERR_INVALID_ARGS;

    osc->node.process = poly_oscillator_process;
    osc->node.num_inputs = 0;
    osc->node.num_outputs = 1;
    osc->node.internal_state = osc;

    osc->type = POLY_WAVE_SINE;
    osc->target_frequency = 440.0f;
    osc->frequency = 440.0f;
    osc->phase = 0.0f;
    osc->sample_rate = sample_rate;

    return POLY_OK;
}

void poly_oscillator_set_type(poly_oscillator_t* osc, poly_wave_type_t type) {
    if (osc) osc->type = type;
}

void poly_oscillator_set_freq(poly_oscillator_t* osc, poly_sample_t freq) {
    if (osc) {
        osc->target_frequency = freq;
    }
}

// PolyBLEP Implementation (Quasi-Band-Limited)
static inline float poly_blep(float t, float dt) {
    if (t < dt) {
        t /= dt;
        return t + t - t * t - 1.0f;
    }
    else if (t > 1.0f - dt) {
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    return 0.0f;
}

void poly_oscillator_process(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
) {
    poly_oscillator_t* osc = (poly_oscillator_t*)node->internal_state;
    poly_sample_t* out = outputs[0];
    
    poly_sample_t current_phase = osc->phase;
    
    // Parameter Smoothing Coeff
    float slew = 0.005f * (osc->target_frequency - osc->frequency); 

    for (poly_uint_t i = 0; i < frames; ++i) {
        // Apply smoothing
        if (fabsf(osc->target_frequency - osc->frequency) > 0.01f) {
            osc->frequency += (osc->target_frequency - osc->frequency) * 0.01f; 
        } else {
             osc->frequency = osc->target_frequency;
        }

        // Phase Inc (normalized 0..1 for PolyBLEP convenience, but we use 2PI)
        float frequency = osc->frequency;
        if (frequency < 0.0f) frequency = 0.0f; // Safety
        
        float dt = frequency / osc->sample_rate;
        poly_sample_t phase_inc = dt * POLY_TWO_PI;
        
        // Normalized time 0..1
        float t = current_phase / POLY_TWO_PI;
        
        poly_sample_t sample = 0.0f;

        switch (osc->type) {
            case POLY_WAVE_SINE:
                sample = sinf(current_phase);
                break;
            case POLY_WAVE_SAW:
                // Naive: 2.0 * t - 1.0 (approximated from phase/PI - 1)
                // Map [0, 2PI] to [-1, 1]
                sample = (2.0f * t) - 1.0f;
                // BLEP correction
                sample -= poly_blep(t, dt);
                break;
            case POLY_WAVE_SQUARE:
                // Naive
                sample = (t < 0.5f) ? 1.0f : -1.0f;
                // BLEP: add correction at 0 and subtract at 0.5
                sample += poly_blep(t, dt);
                sample -= poly_blep(fmodf(t + 0.5f, 1.0f), dt);
                break;
            case POLY_WAVE_TRIANGLE:
                // Map [0, 2PI] to [-1, 1, -1]
                if (current_phase < POLY_PI) {
                    sample = -1.0f + (2.0f * current_phase / POLY_PI);
                } else {
                    sample = 3.0f - (2.0f * current_phase / POLY_PI);
                }
                break;
            case POLY_WAVE_NOISE:
                sample = ((float)rand() / (float)RAND_MAX) * 2.0f - 1.0f;
                break;
        }

        out[i] = sample;

        current_phase += phase_inc;
        while (current_phase >= POLY_TWO_PI) {
            current_phase -= POLY_TWO_PI;
        }
    }

    osc->phase = current_phase;
}
