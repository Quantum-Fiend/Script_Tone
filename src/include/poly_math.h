#ifndef POLY_MATH_H
#define POLY_MATH_H

#include <math.h>
#include "poly_types.h"

// Constants
#define POLY_PI 3.14159265358979323846f
#define POLY_TWO_PI 6.28318530717958647692f

// Inline helpers
static inline poly_sample_t poly_clamp(poly_sample_t val, poly_sample_t min, poly_sample_t max) {
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

static inline poly_sample_t poly_lerp(poly_sample_t a, poly_sample_t b, poly_sample_t t) {
    return a + t * (b - a);
}

static inline poly_sample_t poly_db_to_linear(poly_sample_t db) {
    return powf(10.0f, db * 0.05f);
}

static inline poly_sample_t poly_linear_to_db(poly_sample_t linear) {
    return 20.0f * log10f(linear > 0.00001f ? linear : 0.00001f);
}

#endif // POLY_MATH_H
