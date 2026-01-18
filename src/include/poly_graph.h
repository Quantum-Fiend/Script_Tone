#ifndef POLY_GRAPH_H
#define POLY_GRAPH_H

#include "poly_dsp.h"
#include "poly_types.h"

typedef struct poly_graph_t poly_graph_t;
typedef struct poly_node_wrapper_t poly_node_wrapper_t;

/**
 * @brief Create a new audio graph.
 */
poly_graph_t* poly_graph_create(poly_uint_t sample_rate, poly_uint_t max_nodes);

/**
 * @brief Destroy the graph. Does not free the underlying DSP nodes (user owns them), 
 * but frees the wrappers and structure.
 */
void poly_graph_destroy(poly_graph_t* graph);

/**
 * @brief Add a DSP node to the graph.
 * @return Handle to the node wrapper (opaque pointer) or NULL on failure.
 */
poly_node_wrapper_t* poly_graph_add_node(poly_graph_t* graph, poly_dsp_node_t* node);

/**
 * @brief Remove a node from the graph.
 */
poly_result_t poly_graph_remove_node(poly_graph_t* graph, poly_node_wrapper_t* wrapper);

/**
 * @brief Connect two nodes.
 * @param source Source node wrapper
 * @param source_idx Output index of source
 * @param dest Destination node wrapper
 * @param dest_idx Input index of destination
 */
poly_result_t poly_graph_connect(
    poly_graph_t* graph,
    poly_node_wrapper_t* source, poly_uint_t source_idx,
    poly_node_wrapper_t* dest, poly_uint_t dest_idx
);

/**
 * @brief Disconnect an input.
 */
poly_result_t poly_graph_disconnect(
    poly_graph_t* graph,
    poly_node_wrapper_t* dest, poly_uint_t dest_idx
);

/**
 * @brief Compile/Sort the graph. Must be called after topology changes before processing.
 * Uses Topological Sort to determine execution order.
 */
poly_result_t poly_graph_compile(poly_graph_t* graph);

/**
 * @brief Process one block of audio for the entire graph.
 */
void poly_graph_process(poly_graph_t* graph, poly_uint_t frames);

#endif // POLY_GRAPH_H
