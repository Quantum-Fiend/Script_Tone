# SonicForge Architecture

## Overview
SonicForge (PolyDSP) is a high-performance, real-time audio processing engine written in C, designed to be embedded in multiple languages (Python, Lua, Rust, WASM).

## System Diagram
```mermaid
graph TD
    subgraph Host["Host Languages"]
        Lua[Lua Scripts]
        Py[Python Scripts]
        Rust[Rust Apps]
        JS[WASM/JS]
    end

    subgraph Bindings["Bindings Layer"]
        LuaC[Lua C API]
        CFFI[Python CFFI]
        RFFI[Rust FFI]
        WasmB[WASM Bindings]
    end

    subgraph Core["C Core Engine"]
        AudioIO[Audio I/O Abstraction]
        DSP[DSP Blocks & Graph]
        RingBuf[Ring Buffers]
        Scheduler[Graph Scheduler]
    end

    subgraph Output["Output"]
        DAC[Audio DAC]
    end

    Lua --> LuaC
    Py --> CFFI
    Rust --> RFFI
    JS --> WasmB

    LuaC --> Core
    CFFI --> Core
    RFFI --> Core
    WasmB --> Core

    Core --> DAC
```

## Core Components
1.  **Audio I/O**: Platform-independent abstraction (PortAudio/RtAudio wrapper).
2.  **DSP Graph**: Node-based processing where each node accepts audio buffers and parameters.
3.  **Scheduler**: Topological sort runner that executes nodes in the correct order on the real-time thread.
4.  **Ring Buffers**: Lock-free single-producer single-consumer queues for transferring data between the UI/Scripting thread and the Audio thread.

## Engineering Standards

### Error Handling Strategy
*   **Runtime Safety**: The audio thread MUST NOT throw exceptions or crash.
*   **Error Codes**: The C-API will return integer error codes (`poly_result_t`) for all operations.
*   **Logging**: Errors on the audio thread are pushed to a lock-free error queue to be consumed and logged by a non-real-time thread.

### Concurrency Model
*   **Audio Thread**: High-priority thread. precise timing. NO memory allocation (`malloc`/`free`), NO file I/O, NO system calls that block.
*   **Control Thread (Script/UI)**: Handles graph mutations (adding nodes, connecting edges). Mutations are prepared and atomically swapped or pushed to a command queue for the audio thread.
*   **Synchronization**: Purely lock-free SPSC queues (Ring Buffers). No mutexes on the audio hot-path.

### Security Model
*   **Plugin Isolation**: Plugins are loaded as shared libraries.
*   **Sandboxing**:
    *   Lua scripts run in a restricted Lua state (no OS/File IO access by default).
    *   WASM provides inherent memory sandboxing for web deployment.
*   **Validation**: Graph structure is validated before execution to prevent cycles or invalid connections.
