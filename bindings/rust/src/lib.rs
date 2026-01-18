use std::ffi::{c_void, CStr, CString};
use std::os::raw::{c_float, c_int};

// Raw C-API (linked from polydsp.dll)
#[link(name = "polydsp")]
extern "C" {
    fn poly_create_graph(sample_rate: c_int, max_nodes: c_int) -> *mut c_void;
    fn poly_destroy_graph(graph: *mut c_void);
    fn poly_process_graph(graph: *mut c_void, frames: c_int);
    fn poly_connect(graph: *mut c_void, src: *mut c_void, src_idx: c_int, dst: *mut c_void, dst_idx: c_int) -> c_int;
    
    fn poly_add_oscillator(graph: *mut c_void, freq: c_float) -> *mut c_void;
    fn poly_add_filter(graph: *mut c_void, type_: c_int, cutoff: c_float, q: c_float) -> *mut c_void;
    
    fn poly_osc_set_freq(node: *mut c_void, freq: c_float);
}

// Safe Wrapper
pub struct Graph {
    handle: *mut c_void,
}

pub struct Node {
    handle: *mut c_void,
}

impl Graph {
    pub fn new(sample_rate: i32, max_nodes: i32) -> Self {
        unsafe {
            let handle = poly_create_graph(sample_rate, max_nodes);
            Graph { handle }
        }
    }

    pub fn add_oscillator(&self, freq: f32) -> Node {
        unsafe {
            let handle = poly_add_oscillator(self.handle, freq);
            Node { handle }
        }
    }

    pub fn add_filter(&self, filter_type: i32, cutoff: f32, q: f32) -> Node {
        unsafe {
            let handle = poly_add_filter(self.handle, filter_type, cutoff, q);
            Node { handle }
        }
    }

    pub fn connect(&self, src: &Node, src_idx: i32, dst: &Node, dst_idx: i32) {
        unsafe {
            poly_connect(self.handle, src.handle, src_idx, dst.handle, dst_idx);
        }
    }

    pub fn process(&self, frames: i32) {
        unsafe {
            poly_process_graph(self.handle, frames);
        }
    }
}

impl Drop for Graph {
    fn drop(&mut self) {
        unsafe {
            poly_destroy_graph(self.handle);
        }
    }
}

impl Node {
    pub fn set_freq(&self, freq: f32) {
        unsafe {
            poly_osc_set_freq(self.handle, freq);
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn it_works() {
        let g = Graph::new(44100, 32);
        let osc = g.add_oscillator(440.0);
        let flt = g.add_filter(0, 1000.0, 1.0);
        g.connect(&osc, 0, &flt, 0);
        g.process(128);
    }
}
