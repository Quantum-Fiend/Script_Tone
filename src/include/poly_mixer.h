#ifndef POLY_MIXER_H
#define POLY_MIXER_H

#include "poly_types.h"

/**
 * @brief Mix (sum) source buffer into destination buffer.
 * dest[i] += source[i] * gain
 */
void poly_mix_add(
    poly_sample_t* dest,
    const poly_sample_t* source,
    poly_sample_t gain,
    poly_uint_t frames
);

/**
 * @brief Apply gain to buffer.
 * buffer[i] *= gain
 */
void poly_apply_gain(
    poly_sample_t* buffer,
    poly_sample_t gain,
    poly_uint_t frames
);

/**
 * @brief Zero out a buffer (silence).
 */
void poly_clear_buffer(
    poly_sample_t* buffer,
    poly_uint_t frames
);

#endif // POLY_MIXER_H
