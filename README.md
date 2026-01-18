<div align="center">

# ⚡ SonicForge (PolyDSP)
### High-Performance Audio Processing Engine

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Version](https://img.shields.io/badge/version-1.0.0-green.svg)](search.md)
[![Build Status](https://img.shields.io/badge/build-passing-brightgreen.svg)]()
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()

*A professional C11-based audio engine with Python/Lua bindings, Thread-Safe Graph Pipeline, and SIMD Optimization.*

[Features](#-features) •
[Architecture](#-architecture) •
[Installation](#-installation) •
[Quick Start](#-quick-start) •
[Documentation](#-documentation)

</div>

---

## 🚀 Features

*   **Production Core**: Written in **C11** with **AVX/NEON** SIMD optimizations.
*   **Thread-Safety**: **Lock-Free Command Queues** allow safe graph modification during playback.
*   **High Fidelity**: **PolyBLEP Anti-Aliased Oscillators** and Smooth Parameter Interpolation.
*   **Multi-Language**: Control the engine from **Python**, **Lua**, **Rust**, or **C**.
*   **Visualizer**: Includes a real-time frequency/waveform plotter.
*   **Extensible**: Load custom DSP plugins (`.dll`/`.so`) at runtime.

---

## 🏗 Architecture

SonicForge is built on a layered architecture designed for stability and speed. Note the strict separation between the **Audio Thread** (Real-time safe) and the **Control Thread** (Garbage collected/unsafe).

```mermaid
graph TD
    subgraph "Control Layer (UI/Scripting)"
        Python[Python App]
        Lua[Lua Script]
        User[User Interface]
        Queue[Command Producer]
    end

    subgraph "Core Engine (C11)"
        API[C-API Wrapper]
        Graph[Graph Manager]
        Loader[Plugin Loader]
        
        subgraph "Audio Thread (Real-Time)"
            CommandRx[Command Queue Consumer]
            Sort[Topological Sorter]
            Process[Process Loop]
        end
    end

    subgraph "DSP Layer"
        Osc[PolyBLEP Oscillator]
        Filter[ZDF Filter]
        Env[Envelope]
        Plugin[External Plugin]
    end

    User --> Python
    Python --> API
    Lua --> API
    API --> Queue
    Queue -->|Lock-Free RingBuffer| CommandRx
    CommandRx --> Graph
    Graph --> Sort
    Sort --> Process
    Process --> Osc
    Process --> Filter
    Process --> Plugin
```

---

## 📂 Project Structure

```text
SonicForge/
├── bindings/           # Language Integrations
│   ├── lua/            # Lua C-Module
│   ├── python/         # Python ctypes wrapper
│   └── rust/           # Rust unsafe/safe FFI
├── dist/               # Release builds (ZIPs)
├── docs/               # Architecture & API Guides
├── examples/           # Demo Scripts
│   ├── lua/            # Lua examples
│   └── python/         # Real-time Visualizer
├── plugins/            # External DSP Plugins
│   └── simple_delay/   # Example Delay Plugin
├── scripts/            # Build & Release automation
├── src/                # Core Source Code
│   ├── core/           # Graph, Mixer, Audio I/O
│   ├── dsp/            # Oscillators, Filters
│   └── include/        # Public Headers
└── tests/              # Unit & Stress Tests
```

---

## 🌊 Signal Flow Workflow

The engine uses a dynamic node graph. Signals flow from Sources (Oscillators) through Processors (Filters/Effects) to Sinks (Output).

```mermaid
graph LR
    Input((Input)) -->|Audio Block| OSC1[Oscillator 1]
    Input -->|Audio Block| OSC2[Oscillator 2]
    
    OSC1 -->|Mix| FLT[Filter LPF]
    OSC2 -->|Mix| FLT
    
    FLT -->|Processed| DLY[Delay Plugin]
    DLY -->|Output| OUT((Master Out))
    
    style OSC1 fill:#f9f,stroke:#333
    style OSC2 fill:#f9f,stroke:#333
    style FLT fill:#ccf,stroke:#333
    style DLY fill:#cfc,stroke:#333
```

---

## 🛠 Installation

### Prerequisites
*   **CMake** (3.15+)
*   **C Compiler** (MSVC, GCC, or Clang)
*   **Python 3.8+** (for bindings)

### Build
Run the automated build script:

```cmd
build.cmd
```

This compiles the **Core Engine (`polydsp.dll`)**, **Plugins**, and **Tests**.

---

## ⚡ Quick Start

### 1. Python Visualizer
See the engine in action with the real-time waveform display:

```bash
python examples/python/visualizer.py
```

### 2. Python Scripting
```python
from polydsp import Graph

# Create 44.1kHz Engine
g = Graph(44100, 64)

# Add Nodes
osc = g.add_oscillator(440.0) # A4
flt = g.add_filter(0, 1000.0, 1.0) # Lowpass

# Connect (Osc -> Filter)
g.connect(osc, 0, flt, 0)

# Process 1 Block
g.process(512)
```

### 3. Lua Scripting
```lua
local pdsp = require("polydsp")
local g = pdsp.create_graph(44100, 64)
local osc = g:add_osc(220.0)
g:process(512)
```

---

## 🛡 Stability & Verification

This project adheres to strict production standards:

| Feature | Status | verification |
| :--- | :---: | :--- |
| **Thread Safety** | ✅ | `tests/stress_graph.c` (Lock-Free Queue) |
| **Memory Safety** | ✅ | Zero-malloc during `process()` |
| **Anti-Aliasing** | ✅ | PolyBLEP Implementation |
| **Build CI** | ✅ | CMake + MSVC/GCC |

---

## 🤝 Contributing

We welcome contributions! Please read `docs/CONTRIBUTING.md` for our Code of Conduct and submission guidelines.

---

**License**: MIT  
**Version**: 1.0.0  
**Copyright**: © 2026 SonicForge Team
