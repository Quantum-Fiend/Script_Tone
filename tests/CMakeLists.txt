project(SonicForgeTests)

include_directories(../src/include)

add_executable(stress_graph stress_graph.c)
target_link_libraries(stress_graph PRIVATE polydsp)

add_executable(test_plugin test_plugin.c)
target_link_libraries(test_plugin PRIVATE polydsp)
# Plugin test might need dl helper if not testing via core
