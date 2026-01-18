#ifndef POLY_COMMANDS_H
#define POLY_COMMANDS_H

#include "poly_types.h"
#include "poly_dsp.h"

typedef enum {
    POLY_CMD_ADD_NODE,
    POLY_CMD_REMOVE_NODE,
    POLY_CMD_CONNECT,
    POLY_CMD_DISCONNECT,
    POLY_CMD_PARAM_FLOAT,
    POLY_CMD_PARAM_INT
} poly_command_type_t;

typedef struct {
    poly_command_type_t type;
    union {
        struct {
            poly_dsp_node_t* node;
        } add_node;
        struct {
            void* node_wrapper; // Opaque handle
        } remove_node;
        struct {
            void* src;
            poly_uint_t src_idx;
            void* dst;
            poly_uint_t dst_idx;
        } connect;
        struct {
            void* dst;
            poly_uint_t dst_idx;
        } disconnect;
    } data;
} poly_graph_command_t;

#endif // POLY_COMMANDS_H
