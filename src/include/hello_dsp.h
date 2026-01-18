#ifndef POLY_HELLO_DSP_H
#define POLY_HELLO_DSP_H

#ifdef WIN32
    #ifdef POLY_EXPORTS
        #define POLY_API __declspec(dllexport)
    #else
        #define POLY_API __declspec(dllimport)
    #endif
#else
    #define POLY_API
#endif

// Error codes
typedef enum {
    POLY_OK = 0,
    POLY_ERROR_FAIL = -1
} poly_result_t;

/**
 * @brief Simple test function to verify binding connectivity.
 * Populates the buffer with a test pattern (DC offset).
 * @param buffer Output audio buffer
 * @param size Number of samples
 * @return POLY_OK on success
 */
POLY_API poly_result_t poly_hello_dsp(float* buffer, int size);

#endif // POLY_HELLO_DSP_H
