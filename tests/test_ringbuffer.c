#include <stdio.h>
#include <assert.h>
#include "poly_ringbuffer.h"

int main() {
    printf("Testing RingBuffer...\n");

    const size_t size = 16;
    poly_ringbuffer_t* rb = poly_ringbuffer_create(size);
    assert(rb != NULL);

    // Test Empty
    assert(poly_ringbuffer_read_available(rb) == 0);
    assert(poly_ringbuffer_write_available(rb) == size);

    // Write partial
    char data_in[] = "Hello";
    size_t written = poly_ringbuffer_write(rb, data_in, 5);
    assert(written == 5);
    assert(poly_ringbuffer_read_available(rb) == 5);
    assert(poly_ringbuffer_write_available(rb) == size - 5);

    // Read partial
    char data_out[16];
    size_t read = poly_ringbuffer_read(rb, data_out, 5);
    assert(read == 5);
    data_out[5] = '\0';
    printf("Read Back: %s\n", data_out);
    assert(strcmp(data_out, "Hello") == 0);
    assert(poly_ringbuffer_read_available(rb) == 0);

    // Wrap around test
    // Fill until near end
    // Use dummy data
    for (int i=0; i<10; i++) poly_ringbuffer_write(rb, "x", 1);
    poly_ringbuffer_read(rb, data_out, 10); // Clear it
    
    // Now write pointer is advanced. Write traversing boundary.
    // Assuming implementation details...
    
    poly_ringbuffer_write(rb, "1234567890", 10);
    assert(poly_ringbuffer_read_available(rb) == 10);
    
    read = poly_ringbuffer_read(rb, data_out, 10);
    data_out[10] = '\0';
    assert(strcmp(data_out, "1234567890") == 0);

    poly_ringbuffer_destroy(rb);
    printf("RingBuffer Test PASSED.\n");
    return 0;
}
