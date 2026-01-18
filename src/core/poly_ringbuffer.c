#include "poly_ringbuffer.h"
#include <stdlib.h>
#include <stdatomic.h>
#include <string.h>

struct poly_ringbuffer_t {
    uint8_t* buffer;
    size_t size;
    size_t mask;
    atomic_size_t write_index;
    atomic_size_t read_index;
};

poly_ringbuffer_t* poly_ringbuffer_create(size_t size) {
    // Round up to power of 2 if needed (omitted for brevity, assuming power of 2 for now, or enforce it)
    // For simplicity of this implementation phase, we mandate power of 2 or just trust user.
    // In production we would enforce next_pow2(size).
    
    poly_ringbuffer_t* rb = malloc(sizeof(poly_ringbuffer_t));
    if (!rb) return NULL;

    rb->buffer = malloc(size);
    if (!rb->buffer) {
        free(rb);
        return NULL;
    }

    rb->size = size;
    rb->mask = size - 1;
    atomic_init(&rb->write_index, 0);
    atomic_init(&rb->read_index, 0);

    return rb;
}

void poly_ringbuffer_destroy(poly_ringbuffer_t* rb) {
    if (rb) {
        free(rb->buffer);
        free(rb);
    }
}

size_t poly_ringbuffer_write_available(poly_ringbuffer_t* rb) {
    size_t write_idx = atomic_load_explicit(&rb->write_index, memory_order_relaxed);
    size_t read_idx = atomic_load_explicit(&rb->read_index, memory_order_acquire);
    return rb->size - (write_idx - read_idx);
}

size_t poly_ringbuffer_read_available(poly_ringbuffer_t* rb) {
    size_t write_idx = atomic_load_explicit(&rb->write_index, memory_order_acquire);
    size_t read_idx = atomic_load_explicit(&rb->read_index, memory_order_relaxed);
    return write_idx - read_idx;
}

size_t poly_ringbuffer_write(poly_ringbuffer_t* rb, const void* data, size_t size_bytes) {
    size_t available = poly_ringbuffer_write_available(rb);
    if (size_bytes > available) {
        size_bytes = available;
    }

    if (size_bytes == 0) return 0;

    size_t write_idx = atomic_load_explicit(&rb->write_index, memory_order_relaxed);
    size_t offset = write_idx & rb->mask;
    size_t to_end = rb->size - offset;

    const uint8_t* byte_data = (const uint8_t*)data;

    if (size_bytes <= to_end) {
        memcpy(rb->buffer + offset, byte_data, size_bytes);
    } else {
        memcpy(rb->buffer + offset, byte_data, to_end);
        memcpy(rb->buffer, byte_data + to_end, size_bytes - to_end);
    }

    atomic_store_explicit(&rb->write_index, write_idx + size_bytes, memory_order_release);
    return size_bytes;
}

size_t poly_ringbuffer_read(poly_ringbuffer_t* rb, void* data, size_t size_bytes) {
    size_t available = poly_ringbuffer_read_available(rb);
    if (size_bytes > available) {
        size_bytes = available;
    }

    if (size_bytes == 0) return 0;

    size_t read_idx = atomic_load_explicit(&rb->read_index, memory_order_relaxed);
    size_t offset = read_idx & rb->mask;
    size_t to_end = rb->size - offset;

    uint8_t* byte_data = (uint8_t*)data;

    if (size_bytes <= to_end) {
        memcpy(byte_data, rb->buffer + offset, size_bytes);
    } else {
        memcpy(byte_data, rb->buffer + offset, to_end);
        memcpy(byte_data + to_end, rb->buffer, size_bytes - to_end);
    }

    atomic_store_explicit(&rb->read_index, read_idx + size_bytes, memory_order_release);
    return size_bytes;
}
