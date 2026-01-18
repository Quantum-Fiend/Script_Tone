import ctypes
import os
import sys
import platform

# -- Load Code -- (Copied/Refined from prototype)
def load_library():
    system = platform.system()
    if system == "Windows":
        lib_name = "polydsp.dll"
        search_paths = [
            os.path.join(os.path.dirname(__file__), "../../build/bin/Release"),
            os.path.join(os.path.dirname(__file__), "../../build/bin/Debug"),
            os.path.join(os.path.dirname(__file__), "../../build/bin"),
        ]
    elif system == "Linux":
        lib_name = "libpolydsp.so"
        search_paths = [os.path.join(os.path.dirname(__file__), "../../build/lib")]
    else:
        lib_name = "libpolydsp.dylib"
        search_paths = [os.path.join(os.path.dirname(__file__), "../../build/lib")]

    for path in search_paths:
        candidate = os.path.join(path, lib_name)
        if os.path.exists(candidate):
            return ctypes.CDLL(candidate)
    
    raise FileNotFoundError(f"Could not find {lib_name}")

_lib = None
try:
    _lib = load_library()
    
    # Signatures
    _lib.poly_create_graph.argtypes = [ctypes.c_int, ctypes.c_int]
    _lib.poly_create_graph.restype = ctypes.c_void_p
    
    _lib.poly_process_graph.argtypes = [ctypes.c_void_p, ctypes.c_int]
    
    _lib.poly_add_oscillator.argtypes = [ctypes.c_void_p, ctypes.c_float]
    _lib.poly_add_oscillator.restype = ctypes.c_void_p
    
    _lib.poly_add_filter.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_float, ctypes.c_float]
    _lib.poly_add_filter.restype = ctypes.c_void_p
    
    _lib.poly_connect.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_int, ctypes.c_void_p, ctypes.c_int]

    _lib.poly_node_get_output_buffer.argtypes = [ctypes.c_void_p, ctypes.c_int]
    _lib.poly_node_get_output_buffer.restype = ctypes.POINTER(ctypes.c_float)

except Exception as e:
    print(f"Warning: Failed to load polydsp library: {e}")

# -- OOP Wrappers --

class Node:
    def __init__(self, handle, graph):
        self.handle = handle
        self.graph = graph

    def get_output(self, frames, output_idx=0):
        if _lib and self.handle:
            ptr = _lib.poly_node_get_output_buffer(self.handle, output_idx)
            if ptr:
                # Copy data to python list or numpy (let's return list for stdlib)
                return [ptr[i] for i in range(frames)]
        return [0.0] * frames

class Oscillator(Node):
    def set_freq(self, freq):
        if _lib:
            _lib.poly_osc_set_freq(self.handle, ctypes.c_float(freq))

class Filter(Node):
    def set_params(self, type_idx, cutoff, q):
        if _lib:
            _lib.poly_filter_set_params(self.handle, ctypes.c_int(type_idx), ctypes.c_float(cutoff), ctypes.c_float(q))

class Graph:
    def __init__(self, sample_rate=44100, max_nodes=64):
        self.handle = None
        if _lib:
            self.handle = _lib.poly_create_graph(sample_rate, max_nodes)
    
    def add_oscillator(self, freq=440.0):
        if not self.handle: return None
        h = _lib.poly_add_oscillator(self.handle, freq)
        return Oscillator(h, self)
    
    def add_filter(self, type_idx=0, cutoff=1000.0, q=0.707):
        if not self.handle: return None
        h = _lib.poly_add_filter(self.handle, type_idx, cutoff, q)
        return Filter(h, self)
        
    def connect(self, src_node, src_idx, dst_node, dst_idx):
        if not self.handle: return
        _lib.poly_connect(self.handle, src_node.handle, src_idx, dst_node.handle, dst_idx)
        
    def process(self, frames):
        if not self.handle: return
        _lib.poly_process_graph(self.handle, frames)
    
    def destroy(self):
        if self.handle:
            _lib.poly_destroy_graph(self.handle)
            self.handle = None

if __name__ == "__main__":
    print("PolyDSP Module Loaded. Run example script to test.")
