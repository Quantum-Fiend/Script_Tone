# SonicForge API Reference

## C-API (`poly_c_api.h`)

### Graph
*   `void* poly_create_graph(int sample_rate, int max_nodes)`
*   `void poly_destroy_graph(void* graph)`
*   `void poly_process_graph(void* graph, int frames)`
*   `int poly_connect(void* graph, void* src, int src_idx, void* dst, int dst_idx)`

### Nodes
*   `void* poly_add_oscillator(void* graph, float freq)`
*   `void* poly_add_filter(void* graph, int type, float cutoff, float q)`
*   `void* poly_add_envelope(void* graph, float a, float d, float s, float r)`

### Control
*   `void poly_osc_set_freq(void* node, float freq)`
*   `void poly_filter_set_params(void* node, int type, float cutoff, float q)`

---

## Python API (`polydsp.py`)

### `class Graph`
*   `__init__(sample_rate, max_nodes)`
*   `add_oscillator(freq) -> Oscillator`
*   `add_filter(type, cutoff, q) -> Filter`
*   `connect(src, src_idx, dst, dst_idx)`
*   `process(frames)`

### `class Node`
*   `get_output(frames, index) -> list[float]`

---

## Lua API (`require "polydsp"`)

### Functions
*   `g = polydsp.create_graph(sr, max_nodes)`

### Methods
*   `node = g:add_osc(freq)`
*   `g:connect(node1, 0, node2, 0)`
*   `g:process(frames)`
