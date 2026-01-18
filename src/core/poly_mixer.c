#include "poly_mixer.h"
#include "poly_simd.h"
#include <string.h>

void poly_mix_add(
    poly_sample_t* dest,
    const poly_sample_t* source,
    poly_sample_t gain,
    poly_uint_t frames
) {
    poly_uint_t i = 0;
    
    // SIMD Loop (4 samples at a time)
    poly_float4 v_gain = poly_f4_set(gain);
    
    for (; i + 4 <= frames; i += 4) {
        poly_float4 v_src = poly_f4_load(source + i);
        poly_float4 v_dst = poly_f4_load(dest + i);
        
        // dest = dest + source * gain
        poly_float4 v_res = poly_f4_add(v_dst, poly_f4_mul(v_src, v_gain));
        
        poly_f4_store(dest + i, v_res);
    }

    // Scalar Cleanup
    for (; i < frames; ++i) {
        dest[i] += source[i] * gain;
    }
}

void poly_apply_gain(
    poly_sample_t* buffer,
    poly_sample_t gain,
    poly_uint_t frames
) {
    if (gain == 1.0f) return;
    if (gain == 0.0f) {
        poly_clear_buffer(buffer, frames);
        return;
    }
    
    poly_uint_t i = 0;
    poly_float4 v_gain = poly_f4_set(gain);

    for (; i + 4 <= frames; i += 4) {
        poly_float4 v_buf = poly_f4_load(buffer + i);
        poly_float4 v_res = poly_f4_mul(v_buf, v_gain);
        poly_f4_store(buffer + i, v_res);
    }
    
    for (; i < frames; ++i) {
        buffer[i] *= gain;
    }
}

void poly_clear_buffer(
    poly_sample_t* buffer,
    poly_uint_t frames
) {
    memset(buffer, 0, frames * sizeof(poly_sample_t));
}
