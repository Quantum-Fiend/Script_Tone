#ifndef POLY_TYPES_H
#define POLY_TYPES_H

#include <stdint.h>
#include <stdbool.h>

// Versioning
#define POLY_VERSION_MAJOR 0
#define POLY_VERSION_MINOR 1
#define POLY_VERSION_PATCH 0

// Standard floating point type for audio samples (32-bit float is standard for real-time)
typedef float poly_sample_t;

// Standard integer types
typedef int32_t poly_int_t;
typedef uint32_t poly_uint_t;

// Error Codes
typedef enum {
    POLY_OK = 0,
    POLY_ERR_FAIL = -1,
    POLY_ERR_INVALID_ARGS = -2,
    POLY_ERR_OUT_OF_MEMORY = -3,
    POLY_ERR_BUFFER_FULL = -4,
    POLY_ERR_BUFFER_EMPTY = -5,
    POLY_ERR_NOT_IMPLEMENTED = -6,
    POLY_ERR_DEVICE_INIT = -7
} poly_result_t;

// Audio Format Description
typedef struct {
    poly_uint_t sample_rate;
    poly_uint_t channels;
    poly_uint_t buffer_size; // Frames per buffer
} poly_audio_format_t;

#endif // POLY_TYPES_H
