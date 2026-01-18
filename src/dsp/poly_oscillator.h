#ifndef POLY_OSCILLATOR_H
#define POLY_OSCILLATOR_H

#include "poly_dsp.h"

typedef enum {
    POLY_WAVE_SINE,
    POLY_WAVE_SQUARE,
    POLY_WAVE_SAW,
    POLY_WAVE_TRIANGLE,
    POLY_WAVE_NOISE
} poly_wave_type_t;

typedef struct {
    poly_dsp_node_t node;
    poly_wave_type_t type;
    
    // Smoothing
    poly_sample_t frequency;      // Current frequency
    poly_sample_t target_frequency; // Target frequency
    poly_sample_t freq_slewer;    // Per-sample increment

    poly_sample_t phase;
    poly_sample_t sample_rate;
} poly_oscillator_t;

/**
 * @brief Initialize an oscillator.
 */
poly_result_t poly_oscillator_init(poly_oscillator_t* osc, poly_sample_t sample_rate);

/**
 * @brief Set the waveform type.
 */
void poly_oscillator_set_type(poly_oscillator_t* osc, poly_wave_type_t type);

/**
 * @brief Set the frequency in Hz.
 */
void poly_oscillator_set_freq(poly_oscillator_t* osc, poly_sample_t freq);

/**
 * @brief Process function for the oscillator.
 * Generates audio into output[0]. Ignores inputs.
 */
void poly_oscillator_process(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
);

#endif // POLY_OSCILLATOR_H
