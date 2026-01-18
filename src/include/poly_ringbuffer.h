#ifndef POLY_RINGBUFFER_H
#define POLY_RINGBUFFER_H

#include "poly_types.h"
#include <stddef.h>

typedef struct poly_ringbuffer_t poly_ringbuffer_t;

/**
 * @brief Create a new lock-free ring buffer.
 * @param size Size of the buffer in bytes. Must be a power of 2 for optimization.
 * @return Pointer to new ringbuffer or NULL on failure.
 */
poly_ringbuffer_t* poly_ringbuffer_create(size_t size);

/**
 * @brief Destroy ring buffer and free memory.
 */
void poly_ringbuffer_destroy(poly_ringbuffer_t* rb);

/**
 * @brief Write data to the ring buffer. Safe to call from Producer thread.
 * @param data Data to write
 * @param size_bytes Number of bytes to write
 * @return Number of bytes actually written.
 */
size_t poly_ringbuffer_write(poly_ringbuffer_t* rb, const void* data, size_t size_bytes);

/**
 * @brief Read data from the ring buffer. Safe to call from Consumer thread.
 * @param data Buffer to read into
 * @param size_bytes Number of bytes to read
 * @return Number of bytes actually read.
 */
size_t poly_ringbuffer_read(poly_ringbuffer_t* rb, void* data, size_t size_bytes);

/**
 * @brief Get available number of bytes for reading.
 */
size_t poly_ringbuffer_read_available(poly_ringbuffer_t* rb);

/**
 * @brief Get available space for writing in bytes.
 */
size_t poly_ringbuffer_write_available(poly_ringbuffer_t* rb);

#endif // POLY_RINGBUFFER_H
