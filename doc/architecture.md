# FFI Prototype - Architecture Document

## 1. System Architecture

### 1.1 Layered Architecture

The FFI Prototype follows a layered architecture with clear separation of concerns:

```
┌─────────────────────────────────────────────────────────────┐
│                    Application Layer                         │
│  ┌──────────────────┐          ┌──────────────────┐        │
│  │ Compiler Passes  │          │ User Applications│        │
│  │ (Python/C++)     │          │                  │        │
│  └──────────────────┘          └──────────────────┘        │
└────────────────────┬─────────────────────────────────────────┘
                     │
┌────────────────────▼─────────────────────────────────────────┐
│                  Compiler Infrastructure Layer                │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐         │
│  │ IR Nodes     │  │ IR Module    │  │ Pass System │         │
│  └──────────────┘  └──────────────┘  └──────────────┘         │
└────────────────────┬─────────────────────────────────────────┘
                     │
┌────────────────────▼─────────────────────────────────────────┐
│                    Binding Layer                              │
│  ┌──────────────┐              ┌──────────────┐              │
│  │ Python       │              │ C++          │              │
│  │ Bindings     │              │ Wrapper     │              │
│  │ (PyBind11)   │              │ API         │              │
│  └──────┬───────┘              └──────┬───────┘              │
└─────────┼────────────────────────────┼──────────────────────┘
          │                            │
          └──────────────┬─────────────┘
                         │
┌────────────────────────▼────────────────────────────────────┐
│                  FFI Core Library (C)                         │
│  ┌──────────────────────────────────────────────────────┐   │
│  │  Data Structures                                     │   │
│  │  - FFIAny (type-erased values)                       │   │
│  │  - FFIObject (reference counting)                    │   │
│  │  - PackedFunction (function interface)                │   │
│  └──────────────────────────────────────────────────────┘   │
│  ┌──────────────────────────────────────────────────────┐   │
│  │  Services                                             │   │
│  │  - Function Registry                                  │   │
│  │  - Error Handling (TLS)                              │   │
│  │  - Memory Management                                  │   │
│  └──────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 1.2 Component Interaction

**Data Flow**:
1. Application calls binding layer
2. Binding layer converts types to/from FFIAny
3. Core library handles function lookup and invocation
4. Results flow back through binding layer
5. Application receives converted results

**Control Flow**:
1. Functions registered in core library
2. Registry stores function pointers
3. Lookup by name retrieves function
4. PackedFunction invoked with FFIAny arguments
5. Results returned via FFIAny

---

## 2. Core Components

### 2.1 FFI Core Library

**Purpose**: Provides minimal C ABI for cross-language communication

**Components**:
- **FFIAny**: Type-erased value representation
- **FFIObject**: Reference-counted object base
- **Function Registry**: Global function storage and lookup
- **Error Handling**: TLS-based error propagation
- **Memory Management**: String utilities and object lifecycle

**Design Principles**:
- Minimal dependencies
- C99 standard for portability
- Stable ABI
- Thread-safe where possible

### 2.2 Python Bindings

**Purpose**: Python integration via PyBind11

**Components**:
- Type conversion (Python ↔ FFIAny)
- Function wrapping (Python → PackedFunction)
- Exception handling (FFI errors → Python exceptions)
- Python Function class

**Design Principles**:
- Pythonic API
- Automatic type conversion
- Exception-based error handling

### 2.3 C++ Wrapper API

**Purpose**: Type-safe, convenient C++ interface

**Components**:
- Any class (template-based)
- ObjectRef smart pointer
- Function class
- Exception classes

**Design Principles**:
- Header-only library
- RAII for memory management
- Template-based type safety
- Natural C++ syntax

### 2.4 Compiler Infrastructure

**Purpose**: IR and pass system for compiler applications

**Components**:
- IR Node system
- IR Module
- Pass interface
- Pass manager
- IR serialization

**Design Principles**:
- Extensible node types
- Reference-counted IR
- Pass-based transformation
- Module-based organization

---

## 3. Data Flow Architecture

### 3.1 Function Call Flow

```
Python/C++ Application
    │
    ├─► Binding Layer
    │   ├─► Convert arguments: LangType → FFIAny
    │   └─► Prepare FFIAny array
    │
    ├─► Core Library
    │   ├─► Lookup function in registry
    │   ├─► Invoke PackedFunction
    │   └─► Store result in FFIAny
    │
    ├─► Binding Layer
    │   ├─► Convert result: FFIAny → LangType
    │   └─► Handle errors/exceptions
    │
    └─► Python/C++ Application
        └─► Receive result or exception
```

### 3.2 Object Lifecycle

```
Object Creation
    │
    ├─► FFIObject_Create()
    │   └─► ref_count = 1
    │
    ├─► Object Usage
    │   ├─► Pass to component → IncRef
    │   ├─► Component done → DecRef
    │   └─► ref_count managed automatically
    │
    └─► Object Destruction
        └─► DecRef when ref_count = 0
            └─► deleter() called
            └─► free() called
```

---

## 4. Design Patterns

### 4.1 Type Erasure Pattern

**Application**: PackedFunction, FFIAny

**Benefits**:
- Single interface for all types
- No per-type code generation
- Dynamic function calling

**Implementation**:
- Tagged union for values
- Function pointer for functions
- Handle parameter for closures

### 4.2 Registry Pattern

**Application**: Function registry

**Benefits**:
- Dynamic function lookup
- Late binding
- Extensibility

**Implementation**:
- Global registry map
- Name-based lookup
- Function pointer storage

### 4.3 RAII Pattern

**Application**: C++ wrapper API

**Benefits**:
- Automatic resource management
- Exception safety
- No manual cleanup

**Implementation**:
- Constructors acquire resources
- Destructors release resources
- Smart pointers for objects

### 4.4 Visitor Pattern

**Application**: IR node traversal (implicit)

**Benefits**:
- Extensible node processing
- Separation of traversal and operation

**Implementation**:
- Node type checking
- Type-specific handling
- Recursive traversal

---

## 5. Interface Design

### 5.1 Core C API

**Design Principles**:
- C99 standard
- Minimal dependencies
- Stable ABI
- Clear naming conventions

**Naming Convention**:
- `FFI_` prefix for global functions
- `FFIAny_` prefix for FFIAny operations
- `FFIObject_` prefix for object operations

### 5.2 Python API

**Design Principles**:
- Pythonic interface
- Automatic conversions
- Exception-based errors
- Clear function names

**Naming Convention**:
- snake_case for functions
- PascalCase for classes
- Descriptive names

### 5.3 C++ API

**Design Principles**:
- Type-safe templates
- RAII semantics
- Exception-based errors
- Natural C++ syntax

**Naming Convention**:
- PascalCase for classes
- camelCase for functions
- kConstantName for constants

---

## 6. Extension Architecture

### 6.1 Adding New Languages

**Architecture**:
```
New Language
    │
    ├─► Create Binding Layer
    │   ├─► Type conversion (Lang ↔ FFIAny)
    │   ├─► Function wrapping
    │   └─► Error handling
    │
    └─► Integrate with Core
        └─► Use same FFI Core Library
```

### 6.2 Adding New IR Node Types

**Architecture**:
```
New Node Type
    │
    ├─► Extend IRNode
    │   ├─► Add to IRNodeType enum
    │   ├─► Define node structure
    │   └─► Implement creation/destruction
    │
    └─► Update Infrastructure
        ├─► Serialization
        ├─► Pass system
        └─► Examples
```

### 6.3 Adding New Pass Types

**Architecture**:
```
New Pass
    │
    ├─► Implement PassFunction
    │   ├─► Transform IR
    │   └─► Return modified module
    │
    ├─► Create PassInfo
    │   └─► Metadata (name, dependencies)
    │
    └─► Register with PassManager
        └─► Execute in sequence
```

---

## 7. Security Architecture

### 7.1 Input Validation

**Layers**:
1. Binding layer validates types
2. Core library validates arguments
3. Functions validate internally

**Mechanisms**:
- Type checking in conversions
- Argument count validation
- Null pointer checks

### 7.2 Memory Safety

**Mechanisms**:
- Reference counting prevents leaks
- Bounds checking in arrays
- Proper cleanup in destructors

### 7.3 Error Isolation

**Mechanisms**:
- TLS-based error storage
- Error propagation without crashes
- Exception safety in C++

---

## 8. Performance Architecture

### 8.1 Optimization Strategies

**Stack Allocation**:
- FFIAny on stack (16 bytes)
- No heap allocation for primitives
- Reduced memory overhead

**Reference Counting**:
- No copying of objects
- Shared ownership
- Efficient memory usage

**Template Inlining**:
- C++ templates enable inlining
- Reduced function call overhead
- Better compiler optimization

### 8.2 Performance Characteristics

**FFI Call Overhead**:
- Minimal indirection
- Stack-based arguments
- Efficient type conversion

**Memory Usage**:
- Reference counting (no copying)
- Stack allocation where possible
- Efficient string handling

---

## 9. Testing Architecture

### 9.1 Test Layers

**Unit Tests**:
- Component-level testing
- Isolated functionality
- Fast execution

**Integration Tests**:
- Cross-component testing
- End-to-end scenarios
- Real-world usage

**Performance Tests**:
- Overhead measurement
- Memory profiling
- Comparison benchmarks

### 9.2 Test Organization

```
tests/
├── core/          # Core library tests
├── python/        # Python binding tests
├── cpp/           # C++ wrapper tests
└── compiler/      # Compiler infrastructure tests
```

---

## 10. Deployment Architecture

### 10.1 Build Artifacts

**Libraries**:
- `libffi_core.a` - Core static library
- `libffi_compiler.a` - Compiler static library
- `ffi.so` - Python module

**Headers**:
- `core/include/ffi/` - Core headers
- `cpp/include/ffi/` - C++ wrapper headers
- `compiler/include/ffi/compiler/` - Compiler headers

### 10.2 Distribution

**Components**:
- Core library (C)
- Python bindings
- C++ wrapper (header-only)
- Compiler infrastructure
- Examples and tests

---

## 11. Evolution Path

### 11.1 Short-term Enhancements

1. Enhanced Python IR bindings
2. More compiler passes
3. Performance optimizations
4. Additional examples

### 11.2 Long-term Enhancements

1. Additional language bindings (Rust, Java)
2. Tensor support (DLPack)
3. Async function support
4. Remote procedure calls
5. Reflection and introspection

---

## 12. Architecture Diagrams

### 12.1 Component Diagram

```
[Application] ──► [Binding Layer] ──► [Core Library]
     │                    │                  │
     │                    │                  │
     └────────────────────┴──────────────────┘
                          │
                          ▼
                   [Function Registry]
```

### 12.2 Sequence Diagram

```
Python App    Python Binding    Core Library    C++ Function
    │               │                 │               │
    │──register───►│                 │               │
    │               │──register─────►│               │
    │               │                 │──store───────►│
    │               │                 │               │
    │──call────────►│                 │               │
    │               │──lookup────────►│               │
    │               │                 │──invoke──────►│
    │               │                 │               │──execute
    │               │                 │◄──result──────│
    │               │◄──result───────│               │
    │◄──result──────│                 │               │
```

---

## 13. References

- TVM FFI: Design inspiration
- PyBind11: Python binding technology
- LLVM: Pass infrastructure inspiration
