#include "hello_dsp.h"
#include <stddef.h>

poly_result_t poly_hello_dsp(float* buffer, int size) {
    if (buffer == NULL || size <= 0) {
        return POLY_ERROR_FAIL;
    }

    // Fill buffer with a simple constant value (0.5) to prove we ran
    for (int i = 0; i < size; ++i) {
        buffer[i] = 0.5f;
    }

    return POLY_OK;
}
