import ctypes
import os
import sys
import platform

def load_polydsp():
    # Determine extension based on OS
    system = platform.system()
    if system == "Windows":
        lib_name = "polydsp.dll"
        # Search in typical build directories
        search_paths = [
            os.path.join(os.path.dirname(__file__), "../../build/bin"),
            os.path.join(os.path.dirname(__file__), "../../build/bin/Debug"),
            os.path.join(os.path.dirname(__file__), "../../build/bin/Release"),
        ]
    elif system == "Linux":
        lib_name = "libpolydsp.so"
        search_paths = [os.path.join(os.path.dirname(__file__), "../../build/lib")]
    elif system == "Darwin":
        lib_name = "libpolydsp.dylib"
        search_paths = [os.path.join(os.path.dirname(__file__), "../../build/lib")]
    else:
        raise OSError(f"Unsupported platform: {system}")

    lib_path = None
    for path in search_paths:
        candidate = os.path.join(path, lib_name)
        if os.path.exists(candidate):
            lib_path = candidate
            break
    
    if not lib_path:
        raise FileNotFoundError(f"Could not find {lib_name} in {search_paths}")

    print(f"Loading library from: {lib_path}")
    return ctypes.CDLL(lib_path)

def test_hello_dsp():
    try:
        polydsp = load_polydsp()
        
        # Define function signature
        # int poly_hello_dsp(float* buffer, int size);
        polydsp.poly_hello_dsp.argtypes = [ctypes.POINTER(ctypes.c_float), ctypes.c_int]
        polydsp.poly_hello_dsp.restype = ctypes.c_int

        buffer_size = 32
        BufferType = ctypes.c_float * buffer_size
        audio_buffer = BufferType()

        print("Calling poly_hello_dsp...")
        result = polydsp.poly_hello_dsp(audio_buffer, buffer_size)

        if result == 0:
            print("Success! Return code 0.")
            print(f"First sample value: {audio_buffer[0]} (Expected 0.5)")
            if audio_buffer[0] == 0.5:
                print("Verification PASSED.")
            else:
                print("Verification FAILED: Data mismatch.")
        else:
            print(f"Function returned error code: {result}")

    except Exception as e:
        print(f"Test failed with exception: {e}")

if __name__ == "__main__":
    test_hello_dsp()
