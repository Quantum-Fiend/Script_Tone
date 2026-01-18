#ifndef POLY_SIMD_H
#define POLY_SIMD_H

#include "poly_types.h"
#include <math.h>

// Detect Architecture
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
    #define POLY_SIMD_SSE
    #include <xmmintrin.h>
    #include <emmintrin.h>
#elif defined(__aarch64__) || defined(_M_ARM64)
    #define POLY_SIMD_NEON
    #include <arm_neon.h>
#else
    #define POLY_SIMD_SCALAR
#endif

// Abstraction
#if defined(POLY_SIMD_SSE)

    typedef __m128 poly_float4;

    static inline poly_float4 poly_f4_set(float val) {
        return _mm_set1_ps(val);
    }

    static inline poly_float4 poly_f4_load(const float* ptr) {
        return _mm_loadu_ps(ptr); // Unaligned load safer for generic buffers
    }

    static inline void poly_f4_store(float* ptr, poly_float4 val) {
        _mm_storeu_ps(ptr, val);
    }

    static inline poly_float4 poly_f4_add(poly_float4 a, poly_float4 b) {
        return _mm_add_ps(a, b);
    }

    static inline poly_float4 poly_f4_mul(poly_float4 a, poly_float4 b) {
        return _mm_mul_ps(a, b);
    }

#elif defined(POLY_SIMD_NEON)

    typedef float32x4_t poly_float4;

    static inline poly_float4 poly_f4_set(float val) {
        return vdupq_n_f32(val);
    }

    static inline poly_float4 poly_f4_load(const float* ptr) {
        return vld1q_f32(ptr);
    }

    static inline void poly_f4_store(float* ptr, poly_float4 val) {
        vst1q_f32(ptr, val);
    }

    static inline poly_float4 poly_f4_add(poly_float4 a, poly_float4 b) {
        return vaddq_f32(a, b);
    }

    static inline poly_float4 poly_f4_mul(poly_float4 a, poly_float4 b) {
        return vmulq_f32(a, b);
    }

#else

    // Scalar Fallback
    typedef struct { float v[4]; } poly_float4;

    static inline poly_float4 poly_f4_set(float val) {
        poly_float4 r; r.v[0]=val; r.v[1]=val; r.v[2]=val; r.v[3]=val;
        return r;
    }

    static inline poly_float4 poly_f4_load(const float* ptr) {
        poly_float4 r; 
        r.v[0]=ptr[0]; r.v[1]=ptr[1]; r.v[2]=ptr[2]; r.v[3]=ptr[3];
        return r;
    }

    static inline void poly_f4_store(float* ptr, poly_float4 val) {
        ptr[0]=val.v[0]; ptr[1]=val.v[1]; ptr[2]=val.v[2]; ptr[3]=val.v[3];
    }

    static inline poly_float4 poly_f4_add(poly_float4 a, poly_float4 b) {
        poly_float4 r;
        for(int i=0; i<4; i++) r.v[i] = a.v[i] + b.v[i];
        return r;
    }

    static inline poly_float4 poly_f4_mul(poly_float4 a, poly_float4 b) {
        poly_float4 r;
        for(int i=0; i<4; i++) r.v[i] = a.v[i] * b.v[i];
        return r;
    }

#endif

#endif // POLY_SIMD_H
