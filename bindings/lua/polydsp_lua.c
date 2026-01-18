#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include "poly_c_api.h"

// Metatable names
#define META_GRAPH "PolyDSP.Graph"
#define META_NODE "PolyDSP.Node" // Generic node handle

// -- Graph Methods --

static int l_create_graph(lua_State *L) {
    int sr = (int)luaL_optinteger(L, 1, 44100);
    int max = (int)luaL_optinteger(L, 2, 64);
    
    void* g = poly_create_graph(sr, max);
    if (!g) return 0;
    
    // Userdatum for Graph
    void** udata = (void**)lua_newuserdata(L, sizeof(void*));
    *udata = g;
    
    luaL_getmetatable(L, META_GRAPH);
    lua_setmetatable(L, -2);
    return 1;
}

static int l_graph_process(lua_State *L) {
    void** g_ptr = (void**)luaL_checkudata(L, 1, META_GRAPH);
    int frames = (int)luaL_checkinteger(L, 2);
    
    poly_process_graph(*g_ptr, frames);
    return 0;
}

static int l_graph_add_osc(lua_State *L) {
    void** g_ptr = (void**)luaL_checkudata(L, 1, META_GRAPH);
    double freq = luaL_optnumber(L, 2, 440.0);
    
    void* node = poly_add_oscillator(*g_ptr, (float)freq);
    if (!node) return 0;
    
    void** n_ptr = (void**)lua_newuserdata(L, sizeof(void*));
    *n_ptr = node;
    luaL_getmetatable(L, META_NODE);
    lua_setmetatable(L, -2);
    return 1;
}

static int l_graph_add_filter(lua_State *L) {
    void** g_ptr = (void**)luaL_checkudata(L, 1, META_GRAPH);
    int type = (int)luaL_optinteger(L, 2, 0);
    double cutoff = luaL_optnumber(L, 3, 1000.0);
    double q = luaL_optnumber(L, 4, 1.0);
    
    void* node = poly_add_filter(*g_ptr, type, (float)cutoff, (float)q);
    if (!node) return 0;
    
    void** n_ptr = (void**)lua_newuserdata(L, sizeof(void*));
    *n_ptr = node;
    luaL_getmetatable(L, META_NODE);
    lua_setmetatable(L, -2);
    return 1;
}

static int l_graph_connect(lua_State *L) {
    void** g_ptr = (void**)luaL_checkudata(L, 1, META_GRAPH);
    void** src_ptr = (void**)luaL_checkudata(L, 2, META_NODE);
    int src_idx = (int)luaL_checkinteger(L, 3);
    void** dst_ptr = (void**)luaL_checkudata(L, 4, META_NODE);
    int dst_idx = (int)luaL_checkinteger(L, 5);
    
    poly_connect(*g_ptr, *src_ptr, src_idx, *dst_ptr, dst_idx);
    return 0;
}

// -- Library Registration --

static const struct luaL_Reg graph_methods[] = {
    {"process", l_graph_process},
    {"add_osc", l_graph_add_osc},
    {"add_filter", l_graph_add_filter},
    {"connect", l_graph_connect},
    {NULL, NULL}
};

static const struct luaL_Reg lib_functions[] = {
    {"create_graph", l_create_graph},
    {NULL, NULL}
};

#ifdef _WIN32
__declspec(dllexport)
#endif
int luaopen_polydsp(lua_State *L) {
    // Create Graph Metatable
    luaL_newmetatable(L, META_GRAPH);
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index"); // __index = self
    luaL_setfuncs(L, graph_methods, 0);
    
    // Create Node Metatable
    luaL_newmetatable(L, META_NODE);
    // (Nodes don't have methods in this simple version, but we need type checking)
    
    // Create Lib
    luaL_newlib(L, lib_functions);
    return 1;
}
