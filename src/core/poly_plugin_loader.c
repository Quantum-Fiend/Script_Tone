#include "poly_plugin.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Platform specific includes
#ifdef _WIN32
    #include <windows.h>
    typedef HMODULE poly_lib_handle_t;
#else
    #include <dlfcn.h>
    typedef void* poly_lib_handle_t;
#endif

typedef struct poly_plugin_instance_t {
    poly_lib_handle_t lib_handle;
    const poly_plugin_interface_t* interface;
    poly_dsp_node_t* node;
} poly_plugin_instance_t;

poly_plugin_instance_t* poly_plugin_load(const char* path, poly_uint_t sample_rate) {
    if (!path) return NULL;
    
    poly_lib_handle_t handle = NULL;
    
#ifdef _WIN32
    handle = LoadLibraryA(path);
#else
    handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
#endif
    
    if (!handle) {
        // In real app, get error string (GetLastError / dlerror)
        printf("Failed to load library: %s\n", path);
        return NULL;
    }
    
    // Get Entry Point
    poly_plugin_entry_fn entry = NULL;
    
#ifdef _WIN32
    entry = (poly_plugin_entry_fn)GetProcAddress(handle, POLY_PLUGIN_ENTRY_NAME);
#else
    entry = (poly_plugin_entry_fn)dlsym(handle, POLY_PLUGIN_ENTRY_NAME);
#endif

    if (!entry) {
        printf("Entry point not found in %s\n", path);
#ifdef _WIN32
        FreeLibrary(handle);
#else
        dlclose(handle);
#endif
        return NULL;
    }
    
    const poly_plugin_interface_t* interface = entry();
    if (!interface || !interface->desc || interface->desc->abi_version != POLY_PLUGIN_ABI_VERSION) {
        printf("Invalid plugin interface or ABI version mismatch.\n");
#ifdef _WIN32
        FreeLibrary(handle);
#else
        dlclose(handle);
#endif
        return NULL;
    }
    
    // Instantiate
    poly_dsp_node_t* node = interface->instantiate(sample_rate);
    if (!node) {
        printf("Failed to instantiate plugin node.\n");
#ifdef _WIN32
        FreeLibrary(handle);
#else
        dlclose(handle);
#endif
        return NULL;
    }
    
    poly_plugin_instance_t* instance = malloc(sizeof(poly_plugin_instance_t));
    instance->lib_handle = handle;
    instance->interface = interface;
    instance->node = node;
    
    printf("Loaded Plugin: %s v%s by %s\n", 
        interface->desc->name, interface->desc->version, interface->desc->author);
        
    return instance;
}

void poly_plugin_unload(poly_plugin_instance_t* instance) {
    if (!instance) return;
    
    if (instance->interface && instance->interface->cleanup && instance->node) {
        instance->interface->cleanup(instance->node);
    }
    
    if (instance->lib_handle) {
#ifdef _WIN32
        FreeLibrary(instance->lib_handle);
#else
        dlclose(instance->lib_handle);
#endif
    }
    
    free(instance);
}
