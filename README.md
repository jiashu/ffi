# FFI Prototype

A Foreign Function Interface (FFI) prototype that enables seamless object and function call interoperability between Python and C++. This prototype demonstrates how compiler passes can be implemented in either language and work together seamlessly.

## Features

- **Core FFI Library**: Minimal C ABI for cross-language communication
- **Python Bindings**: PyBind11-based bindings for Python integration
- **C++ Wrapper API**: Header-only C++ library for convenient FFI usage
- **Compiler Infrastructure**: Minimal compiler IR and pass infrastructure
- **Example Passes**: Sample passes in both Python and C++

## Building

### Prerequisites

- CMake 3.15 or higher
- C compiler (GCC 7+ or Clang 8+)
- C++ compiler (GCC 7+ or Clang 8+)
- Python 3.8 or higher
- PyBind11 (automatically fetched by CMake)

### Build Instructions

```bash
mkdir build
cd build
cmake ..
make
```

### Running Tests

```bash
cd build
ctest --output-on-failure
```

Or run individual tests:
```bash
./tests/core/test_ffi_any
./tests/cpp/test_any
./tests/compiler/test_compiler
```

### Running Examples

**C Example:**
```bash
cd build
./core/simple_example
```

**C++ Example:**
```bash
cd build
./core/cpp_simple_example
```

**Python Example:**
```bash
cd ffi
python3 examples/python/simple_example.py
```

## Project Structure

```
ffi/
├── core/              # Core FFI library (C)
├── python/            # Python bindings (PyBind11)
├── cpp/                # C++ wrapper API
├── compiler/           # Compiler infrastructure
├── passes/             # Example compiler passes
│   ├── cpp/           # C++ passes
│   └── python/        # Python passes
├── tests/              # Test suite
└── examples/           # Example code
```

## Usage Examples

### Python

```python
import ffi

# Register a Python function
def add(a, b):
    return a + b

ffi.register_function("add", add)

# Get and call the function
func = ffi.get_function("add")
result = func(10, 20)  # Returns 30
```

### C++

```cpp
#include <ffi/ffi.hpp>

using namespace ffi;

// Register a function
RegisterFunction("multiply", multiply_function);

// Get and call the function
Function func = GetFunction("multiply");
Any result = func(6, 7);  // Returns 42
```

## Architecture

The FFI prototype consists of several layers:

1. **Core Library (C)**: Minimal ABI with FFIAny, FFIObject, function registry
2. **Python Bindings**: PyBind11 wrappers for Python integration
3. **C++ Wrapper**: Header-only library for convenient C++ usage
4. **Compiler Infrastructure**: IR nodes, modules, passes, pass manager
5. **Example Passes**: Demonstrates cross-language pass interoperability

## Design Principles

- **Minimal ABI**: Core library is written in C for maximum compatibility
- **Type Safety**: C++ wrapper provides type-safe interfaces
- **Reference Counting**: Automatic memory management across boundaries
- **Error Handling**: TLS-based error propagation with exception support
- **Extensibility**: Easy to add new passes and functionality

## Documentation

### Comprehensive Documentation (in `doc/`)

- **[Requirements](doc/requirements.md)** - Functional and non-functional requirements
- **[Design](doc/design.md)** - Architecture and design decisions
- **[Architecture](doc/architecture.md)** - System architecture and components
- **[Implementation](doc/implementation.md)** - Implementation guide
- **[Usage Guide](doc/usage.md)** - How to use the FFI Prototype
- **[API Reference](doc/api_reference.md)** - Complete API documentation
- **[Troubleshooting](doc/troubleshooting.md)** - Common issues and solutions

### Project Documents (in `../cursor/`)

- [Design Document](../cursor/design_document.md)
- [Implementation Plan](../cursor/implementation_plan.md)
- [Action List](../cursor/action_list.md)
- [Progress Report](../cursor/progress_report.md)

## Status

✅ Phase 1: Core FFI Library - Completed
✅ Phase 2: Python Bindings - Completed
✅ Phase 3: C++ Wrapper API - Completed
✅ Phase 4: Compiler Infrastructure - Completed
🔄 Phase 5: Example Passes - In Progress

## License

This is a prototype implementation for demonstration purposes.
