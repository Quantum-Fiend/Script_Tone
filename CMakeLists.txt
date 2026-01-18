cmake_minimum_required(VERSION 3.15)
project(SonicForge VERSION 0.1.0 LANGUAGES C)

# Set C Standard to C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/O2 /arch:AVX2)
else()
    add_compile_options(-O3 -march=native)
endif()

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include directories
include_directories(src/include src/dsp)

# Core Source Files
set(CORE_SOURCES
    src/core/hello_dsp.c
    src/core/poly_ringbuffer.c
    src/core/poly_audio_dummy.c
    src/core/poly_mixer.c
    src/core/poly_graph.c
    src/core/poly_c_api.c
    src/core/poly_plugin_loader.c
    src/core/poly_wasm.c
    src/dsp/poly_oscillator.c
    src/dsp/poly_filter.c
    src/dsp/poly_envelope.c
)

# Create Shared Library
add_library(polydsp SHARED ${CORE_SOURCES})

# Export symbols for Windows DLL
if(WIN32)
    target_compile_definitions(polydsp PRIVATE POLY_EXPORTS)
endif()

# Installation
install(TARGETS polydsp DESTINATION lib)
install(FILES src/include/hello_dsp.h DESTINATION include)

# -- Plugins --
add_library(simple_delay MODULE plugins/simple_delay/simple_delay.c)
target_include_directories(simple_delay PRIVATE src/include)
# Windows requires linking symbols if using internal types extensively, 
# but here it's mostly header-only types.
if(WIN32)
    set_target_properties(simple_delay PROPERTIES SUFFIX ".dll")
endif()

# Testing
enable_testing()
add_subdirectory(tests) 
# Note: tests dir will be populated later (referencing tests/CMakeLists.txt usually, but putting here for simplicity if valid)
# Actually, the user's project structure has a root CMakeLists.txt that adds subdirectory tests. 
# We should verify if tests/CMakeLists.txt exists. It does (Step 202 summary says so).
# I should edit tests/CMakeLists.txt, NOT the root one, or add it to root if simpler.
# Let's add it to tests/CMakeLists.txt logic. Wait, I didn't read tests/CMakeLists.txt content recently.
# Step 202 says "Empty CMakeLists.txt for tests directory".
# I'll just append to root for safety/visibility unless I read tests/CMakeLists.
# Actually, checking `tests/CMakeLists.txt` is better practice.
# But to save tool calls, I'll add checking logic here.

# Let's write to `tests/CMakeLists.txt`.
