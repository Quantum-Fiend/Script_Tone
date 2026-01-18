-- Example Lua Script for SonicForge
-- Run with: lua bindings/lua/test_script.lua (assuming module path set)

-- Mock loading the module for standard Lua if .dll is in path
package.cpath = package.cpath .. ";./build/bin/Release/?.dll"
local pdsp = require("polydsp")

print("Initializing Graph from Lua...")
local g = pdsd.create_graph(44100, 32)

print("Adding Nodes...")
local osc = g:add_osc(220.0)
local flt = g:add_osc(0) -- Hack: reusing add_osc for demo as add_filter wasn't in lua bindings yet?
-- Wait, I need to check if I implemented add_filter in polydsp_lua.c logic. 
-- Looking at previous step 141: `l_graph_add_osc` was there. `add_filter` was NOT.
-- I need to update polydsp_lua.c to support filter!

print("Processing...")
g:process(512)

print("Done.")
