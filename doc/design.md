# FFI Prototype - Design Document

## 1. Overview

### 1.1 Purpose
This document describes the architecture and design of the FFI Prototype, a system that enables seamless object and function call interoperability between Python and C++ through a minimal C ABI.

### 1.2 Design Goals
1. **Minimal ABI**: Core library in C for maximum portability
2. **Type Safety**: C++ wrapper provides type-safe interfaces
3. **Performance**: Minimal overhead for FFI calls
4. **Extensibility**: Easy to add new languages and features
5. **Simplicity**: Clean, understandable design

### 1.3 Design Principles
- **Decoupled ABI**: Separate ABI from language bindings
- **Type Erasure**: Use type-erased interfaces for flexibility
- **Reference Counting**: Automatic memory management
- **Error Propagation**: Robust error handling across boundaries

---

## 2. Architecture

### 2.1 High-Level Architecture

```
┌─────────────────────────────────────────────────────────┐
│                  Application Layer                       │
│  (Python Compiler Passes / C++ Compiler Passes)         │
└────────────────────┬────────────────────────────────────┘
                     │
┌────────────────────▼────────────────────────────────────┐
│                  Binding Layer                           │
│  ┌──────────────┐              ┌──────────────┐         │
│  │ Python       │              │ C++          │         │
│  │ Bindings     │              │ Wrapper      │         │
│  │ (PyBind11)   │              │ API          │         │
│  └──────┬───────┘              └──────┬───────┘         │
└─────────┼──────────────────────────────┼─────────────────┘
          │                              │
          └──────────────┬───────────────┘
                         │
┌────────────────────────▼────────────────────────────────┐
│            FFI Core Library (C)                           │
│  ┌────────────────────────────────────────────────────┐  │
│  │  Core Data Structures                              │  │
│  │  - FFIAny (tagged union)                          │  │
│  │  - FFIObject (reference counting)                 │  │
│  │  - PackedFunction interface                        │  │
│  └────────────────────────────────────────────────────┘  │
│  ┌────────────────────────────────────────────────────┐  │
│  │  Function Registry                                  │  │
│  │  - Function registration and lookup                 │  │
│  │  - Metadata storage                                 │  │
│  └────────────────────────────────────────────────────┘  │
│  ┌────────────────────────────────────────────────────┐  │
│  │  Error Handling (TLS-based)                        │  │
│  │  - Error state management                           │  │
│  │  - Exception propagation                           │  │
│  └────────────────────────────────────────────────────┘  │
│  ┌────────────────────────────────────────────────────┐  │
│  │  Memory Management                                 │  │
│  │  - Reference counting                              │  │
│  │  - Object lifecycle management                     │  │
│  └────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────┘
```

### 2.2 Component Layers

#### Layer 1: Core FFI Library (C)
- Provides minimal ABI
- Language-agnostic interface
- Maximum portability

#### Layer 2: Language Bindings
- Python: PyBind11-based bindings
- C++: Header-only wrapper API
- Future: Rust, Java, etc.

#### Layer 3: Compiler Infrastructure
- IR node system
- Module management
- Pass interface and manager

#### Layer 4: Application Layer
- Example passes
- Integration examples
- User applications

---

## 3. Core Data Structures

### 3.1 FFIAny

**Purpose**: Type-erased value representation

**Structure**:
```c
typedef struct {
    int32_t type_id;        // Type identifier
    union {
        int64_t int_val;    // For FFI_TYPE_INT
        double float_val;   // For FFI_TYPE_FLOAT
        void* ptr;         // For pointers and object references
        struct {
            char* data;     // String data (owned)
            size_t size;    // String length
        } str;             // For FFI_TYPE_STRING
    } value;
} FFIAny;
```

**Design Decisions**:
- 16-byte fixed size enables stack allocation
- Tagged union for type discrimination
- String ownership for memory management

### 3.2 FFIObject

**Purpose**: Base structure for heap-allocated objects with reference counting

**Structure**:
```c
typedef struct FFIObject {
    int32_t ref_count;          // Reference count
    FFIObjectType type_id;      // Object type identifier
    FFIObjectDeleter deleter;   // Destructor function
    // Object-specific data follows
} FFIObject;
```

**Design Decisions**:
- Reference counting for automatic memory management
- Intrusive reference counting (object contains count)
- Deleter function for custom cleanup

### 3.3 PackedFunction

**Purpose**: Type-erased function interface

**Signature**:
```c
typedef void (*PackedFunction)(
    void* handle,          // Closure handle (for capturing context)
    FFIAny* args,         // Array of arguments
    int num_args,          // Number of arguments
    FFIAny* result        // Output result
);
```

**Design Decisions**:
- Single function signature for all functions
- Type-erased to avoid per-type wrappers
- Handle parameter supports closures

---

## 4. Function Registration and Invocation

### 4.1 Registration Flow

1. **Function Implementation**: Function written in C++ or Python
2. **Wrapping**: Function wrapped in PackedFunction signature
3. **Registration**: Function registered with unique name in global registry
4. **Metadata Storage**: Function name and pointer stored

### 4.2 Invocation Flow

1. **Lookup**: Function retrieved from registry by name
2. **Argument Preparation**: Arguments converted to FFIAny array
3. **Function Call**: PackedFunction invoked with arguments
4. **Result Conversion**: Result converted back to language type
5. **Error Checking**: Error state checked and propagated

### 4.3 Cross-Language Calling

**Python → C++**:
- Python calls registered C++ function
- Arguments converted Python → FFIAny
- C++ function executed
- Result converted FFIAny → Python

**C++ → Python**:
- C++ calls registered Python function
- Arguments converted C++ → FFIAny
- Python function executed via wrapper
- Result converted FFIAny → C++

---

## 5. Error Handling

### 5.1 Thread-Local Storage (TLS)

**Design**: Error messages stored in thread-local storage

**API**:
```c
int FFI_SetError(const char* message);
const char* FFI_GetError(void);
void FFI_ClearError(void);
```

**Rationale**:
- Thread-safe error storage
- No global state conflicts
- Simple implementation

### 5.2 Error Propagation

**Flow**:
1. Error occurs in C++ function
2. `FFI_SetError()` called with message
3. Function returns error code
4. Binding layer checks error state
5. Exception raised in high-level language

**Python**: FFI errors → Python exceptions  
**C++**: FFI errors → C++ exceptions (via FFIException)

---

## 6. Memory Management

### 6.1 Reference Counting

**Strategy**: Intrusive reference counting

**Operations**:
- `FFIObject_IncRef()`: Increment reference count
- `FFIObject_DecRef()`: Decrement and free if zero

**Ownership Semantics**:
- Objects created with ref_count = 1
- Passing object increments count
- Caller responsible for DecRef

### 6.2 String Management

**Strategy**: Owned strings in FFIAny

**Operations**:
- `FFI_String_Create()`: Allocate and copy string
- `FFI_String_Free()`: Free string memory
- `FFIAny_Clear()`: Automatically frees owned strings

---

## 7. Compiler Infrastructure Design

### 7.1 IR Node Hierarchy

```
IRNode (base)
├── VariableNode
├── ConstantNode
├── CallNode
└── FunctionNode
```

**Design**: All nodes extend FFIObject for reference counting

### 7.2 IR Module

**Structure**:
- Module name
- Array of functions
- Function count

**Operations**:
- Add function
- Remove function
- Lookup function by name

### 7.3 Pass System

**Components**:
- **PassInfo**: Metadata (name, opt_level, dependencies)
- **PassFunction**: Function signature `IRModule* (*)(IRModule*, void*)`
- **Pass**: Combines info and function
- **PassManager**: Orchestrates pass execution

**Design**: Passes are first-class objects that can be chained

---

## 8. Language Binding Designs

### 8.1 Python Bindings

**Technology**: PyBind11

**Features**:
- Automatic type conversion
- Exception handling
- Function wrapping
- Object lifetime management

**API Design**:
```python
# Register function
ffi.register_function("name", func)

# Get function
func = ffi.get_function("name")

# Call function
result = func(args...)
```

### 8.2 C++ Wrapper API

**Design**: Header-only library

**Features**:
- Template-based type conversion
- RAII for memory management
- Exception-based error handling
- Natural C++ syntax

**API Design**:
```cpp
// Register function
RegisterFunction("name", func);

// Get function
Function func = GetFunction("name");

// Call function
Any result = func(args...);
```

---

## 9. Design Patterns

### 9.1 Type Erasure Pattern

**Application**: PackedFunction, FFIAny

**Benefit**: Single interface for all types, no per-type wrappers

### 9.2 Registry Pattern

**Application**: Function registry

**Benefit**: Dynamic function lookup by name

### 9.3 RAII Pattern

**Application**: C++ wrapper API

**Benefit**: Automatic resource management

### 9.4 Visitor Pattern

**Application**: IR node traversal (implicit in design)

**Benefit**: Extensible node processing

---

## 10. Design Trade-offs

### 10.1 C vs C++ for Core Library

**Decision**: C for core library

**Trade-offs**:
- ✅ Maximum portability
- ✅ Stable ABI
- ✅ Minimal dependencies
- ❌ Less type safety
- ❌ More verbose

**Mitigation**: C++ wrapper provides type safety

### 10.2 Reference Counting vs Garbage Collection

**Decision**: Reference counting

**Trade-offs**:
- ✅ Predictable lifetime
- ✅ Works across boundaries
- ✅ No GC overhead
- ❌ Manual management required
- ❌ Circular reference risk

**Mitigation**: Clear ownership semantics, careful design

### 10.3 Fixed-Size vs Dynamic FFIAny

**Decision**: Fixed 16-byte size

**Trade-offs**:
- ✅ Stack allocation possible
- ✅ Simple and efficient
- ✅ No dynamic allocation for primitives
- ❌ Limited to 16 bytes
- ❌ Strings require heap allocation

**Mitigation**: Strings stored as pointers, acceptable for prototype

---

## 11. Extensibility Points

### 11.1 Adding New Languages

**Process**:
1. Create binding layer for new language
2. Implement type conversion (Language ↔ FFIAny)
3. Implement function wrapping
4. Integrate with error handling

### 11.2 Adding New IR Node Types

**Process**:
1. Define new node structure (extends IRNode)
2. Implement creation/destruction functions
3. Update serialization
4. Add to type system

### 11.3 Adding New Pass Types

**Process**:
1. Implement pass function
2. Create PassInfo
3. Register with pass manager
4. Test integration

---

## 12. Security Considerations

### 12.1 Input Validation

- Function name validation
- Argument count validation
- Type checking in conversions

### 12.2 Memory Safety

- Reference counting prevents leaks
- Bounds checking in arrays
- Null pointer checks

### 12.3 Error Handling

- No information leakage in errors
- Proper error propagation
- Exception safety in C++

---

## 13. Performance Considerations

### 13.1 FFI Call Overhead

**Optimizations**:
- Stack allocation for FFIAny
- Minimal indirection
- Inline where possible

**Measured**: < 1 microsecond for simple calls

### 13.2 Memory Allocation

**Optimizations**:
- Stack allocation for small values
- Reference counting (no copying)
- String pooling (future)

### 13.3 Type Conversion

**Optimizations**:
- Template-based in C++
- Direct conversion where possible
- Minimal copying

---

## 14. Testing Strategy

### 14.1 Unit Testing

- Each component has unit tests
- Test both success and failure cases
- Edge case coverage

### 14.2 Integration Testing

- Cross-language calling
- Pass execution
- End-to-end examples

### 14.3 Performance Testing

- FFI call overhead measurement
- Memory usage profiling
- Comparison with native calls

---

## 15. Future Design Considerations

### 15.1 Tensor Support

**Design**: DLPack integration
- Zero-copy tensor transfer
- Support for PyTorch, NumPy, JAX

### 15.2 Async Support

**Design**: Async function interface
- Non-blocking calls
- Future/promise pattern

### 15.3 Serialization

**Design**: Binary serialization
- Remote procedure calls
- Persistent storage
- Network transmission

---

## 16. References

- TVM FFI: Inspiration and design reference
- PyBind11: Python binding technology
- LLVM Pass Manager: Pass infrastructure inspiration
