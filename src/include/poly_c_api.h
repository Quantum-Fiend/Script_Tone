#ifndef POLY_C_API_H
#define POLY_C_API_H

#include "poly_types.h"

// DLL Export Macro
#ifdef _WIN32
    #ifdef POLY_EXPORTS
        #define POLY_API __declspec(dllexport)
    #else
        #define POLY_API __declspec(dllimport)
    #endif
#else
    #define POLY_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

// -- Graph Management --

/**
 * @brief Create a new graph.
 */
POLY_API void* poly_create_graph(int sample_rate, int max_nodes);

/**
 * @brief Destroy a graph.
 */
POLY_API void poly_destroy_graph(void* graph_handle);

/**
 * @brief Process audio block.
 */
POLY_API void poly_process_graph(void* graph_handle, int frames);

/**
 * @brief Connect nodes.
 */
POLY_API int poly_connect(void* graph_handle, void* src_node, int src_idx, void* dst_node, int dst_idx);


// -- Node Creation --

/**
 * @brief Add an oscillator node to the graph.
 * @return Opaque handle to the node wrapper.
 */
POLY_API void* poly_add_oscillator(void* graph_handle, float freq);

/**
 * @brief Add a filter node to the graph.
 */
POLY_API void* poly_add_filter(void* graph_handle, int type, float cutoff, float q);

/**
 * @brief Add an envelope node to the graph.
 */
POLY_API void* poly_add_envelope(void* graph_handle, float a, float d, float s, float r);


// -- Node Control --

/**
 * @brief Generic parameter set (Simple version for Phase 3).
 * Actual engine would likely use ID-based params or specific functions.
 * For now, we'll expose specific setters for simplicity of binding.
 */
POLY_API void poly_osc_set_freq(void* node_handle, float freq);
POLY_API void poly_osc_set_type(void* node_handle, int type);

POLY_API void poly_filter_set_params(void* node_handle, int type, float cutoff, float q);

POLY_API void poly_envelope_gate(void* node_handle, int gate_open);

/**
 * @brief Get pointer to a node's output buffer.
 * @return Pointer to float array, or NULL. Valid until next graph change.
 */
POLY_API float* poly_node_get_output_buffer(void* node_handle, int output_idx);

POLY_API const char* poly_get_last_error();


#ifdef __cplusplus
}
#endif

#endif // POLY_C_API_H
