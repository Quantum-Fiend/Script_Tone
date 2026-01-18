#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include "poly_c_api.h"

// Emscripten Binding
// These functions are exported to the JS Module.

EMSCRIPTEN_KEEPALIVE
void* wasm_create_graph(int sample_rate, int max_nodes) {
    return poly_create_graph(sample_rate, max_nodes);
}

EMSCRIPTEN_KEEPALIVE
void wasm_destroy_graph(void* graph) {
    poly_destroy_graph(graph);
}

EMSCRIPTEN_KEEPALIVE
void wasm_process_graph(void* graph, int frames) {
    poly_process_graph(graph, frames);
}

EMSCRIPTEN_KEEPALIVE
void* wasm_add_oscillator(void* graph, float freq) {
    return poly_add_oscillator(graph, freq);
}

EMSCRIPTEN_KEEPALIVE
void* wasm_add_filter(void* graph, int type, float cutoff, float q) {
    return poly_add_filter(graph, type, cutoff, q);
}

EMSCRIPTEN_KEEPALIVE
void wasm_connect(void* graph, void* src, int src_idx, void* dst, int dst_idx) {
    poly_connect(graph, src, src_idx, dst, dst_idx);
}

EMSCRIPTEN_KEEPALIVE
float* wasm_get_buffer(void* node, int idx) {
    return poly_node_get_output_buffer(node, idx);
}

#endif // __EMSCRIPTEN__
