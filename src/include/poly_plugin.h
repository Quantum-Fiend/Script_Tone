#ifndef POLY_PLUGIN_H
#define POLY_PLUGIN_H

#include "poly_types.h"
#include "poly_dsp.h"

// ABI Version to ensure compatibility
#define POLY_PLUGIN_ABI_VERSION 1

// Plugin Descriptor
typedef struct {
    const char* name;
    const char* version;
    const char* author;
    poly_uint_t num_inputs;
    poly_uint_t num_outputs;
    // Helper to identify ABI version
    poly_uint_t abi_version; 
} poly_plugin_desc_t;

// Factory Functions (Plugin must implement these)
typedef poly_dsp_node_t* (*poly_plugin_instantiate_fn)(poly_uint_t sample_rate);
typedef void (*poly_plugin_cleanup_fn)(poly_dsp_node_t* node);

// The main entry point structure exported by the plugin
typedef struct {
    const poly_plugin_desc_t* desc;
    poly_plugin_instantiate_fn instantiate;
    poly_plugin_cleanup_fn cleanup;
} poly_plugin_interface_t;

// Standard Export Name
// Plugins must export a function:
// POLY_API const poly_plugin_interface_t* poly_plugin_entry();
#define POLY_PLUGIN_ENTRY_NAME "poly_plugin_entry"

typedef const poly_plugin_interface_t* (*poly_plugin_entry_fn)();

#endif // POLY_PLUGIN_H
