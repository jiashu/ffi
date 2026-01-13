# FFI Prototype - Implementation Guide

## 1. Overview

This document provides detailed implementation information for the FFI Prototype, including code organization, build system, and implementation details for each component.

## 2. Code Organization

### 2.1 Directory Structure

```
ffi/
├── core/                    # Core FFI library (C)
│   ├── include/ffi/        # Public headers
│   └── src/                # Implementation
├── python/                  # Python bindings
│   └── src/                # PyBind11 bindings
├── cpp/                     # C++ wrapper API
│   └── include/ffi/        # Header-only library
├── compiler/                # Compiler infrastructure
│   ├── include/ffi/compiler/
│   └── src/
├── passes/                  # Example passes
│   ├── cpp/                # C++ passes
│   └── python/             # Python passes
├── tests/                   # Test suite
│   ├── core/
│   ├── python/
│   ├── cpp/
│   └── compiler/
├── examples/                # Example code
│   ├── python/
│   └── cpp/
└── doc/                     # Documentation
```

### 2.2 Build System

**CMake Structure**:
- Root `CMakeLists.txt`: Project configuration
- Component `CMakeLists.txt`: Each component's build
- Test `CMakeLists.txt`: Test configuration

**Dependencies**:
- Core: C99 standard library, pthread
- Python: PyBind11 (fetched automatically)
- C++: C++17 standard library

---

## 3. Core FFI Library Implementation

### 3.1 FFIAny Implementation

**File**: `core/include/ffi/ffi_any.h`, `core/src/ffi_any.c`

**Key Functions**:
```c
// Getters
int64_t FFIAny_GetInt(const FFIAny* any);
double FFIAny_GetFloat(const FFIAny* any);
const char* FFIAny_GetString(const FFIAny* any);

// Setters
void FFIAny_SetInt(FFIAny* any, int64_t value);
void FFIAny_SetFloat(FFIAny* any, double value);
void FFIAny_SetString(FFIAny* any, const char* value);
```

**Implementation Notes**:
- Strings are owned by FFIAny (allocated with `FFI_String_Create`)
- `FFIAny_Clear()` frees owned resources
- Type checking in getters for safety

### 3.2 FFIObject Implementation

**File**: `core/include/ffi/ffi_object.h`, `core/src/ffi_object.c`

**Key Functions**:
```c
FFIObject* FFIObject_Create(FFIObjectType type_id, 
                             FFIObjectDeleter deleter, 
                             size_t size);
void FFIObject_IncRef(FFIObject* obj);
void FFIObject_DecRef(FFIObject* obj);
```

**Implementation Notes**:
- Objects allocated with `malloc`
- Initial ref_count = 1
- DecRef frees when count reaches zero
- Deleter called before freeing

### 3.3 Function Registry Implementation

**File**: `core/include/ffi/ffi_registry.h`, `core/src/ffi_registry.c`

**Key Functions**:
```c
int FFI_RegisterFunction(const char* name, PackedFunction func);
PackedFunction FFI_GetFunction(const char* name);
int FFI_UnregisterFunction(const char* name);
```

**Implementation Notes**:
- Fixed-size array registry (256 entries for prototype)
- Linear search for lookup (acceptable for prototype)
- Thread-safe registration (mutex can be added)

### 3.4 Error Handling Implementation

**File**: `core/include/ffi/ffi_error.h`, `core/src/ffi_error.c`

**Implementation**:
- Thread-local storage using `__thread` keyword
- 512-byte error message buffer
- `FFI_SetError()` returns -1 for convenience

---

## 4. Python Bindings Implementation

### 4.1 Type Conversion

**Python → FFIAny**:
```cpp
static void py_to_ffi_any(py::object obj, FFIAny* any) {
    if (obj.is_none()) {
        FFIAny_SetNone(any);
    } else if (py::isinstance<py::int_>(obj)) {
        FFIAny_SetInt(any, obj.cast<int64_t>());
    } else if (py::isinstance<py::float_>(obj)) {
        FFIAny_SetFloat(any, obj.cast<double>());
    } else if (py::isinstance<py::str>(obj)) {
        std::string str = obj.cast<std::string>();
        FFIAny_SetString(any, str.c_str());
    }
}
```

**FFIAny → Python**:
```cpp
static py::object ffi_any_to_py(const FFIAny* any) {
    switch (FFIAny_GetType(any)) {
        case FFI_TYPE_INT:
            return py::cast(FFIAny_GetInt(any));
        case FFI_TYPE_FLOAT:
            return py::cast(FFIAny_GetFloat(any));
        case FFI_TYPE_STRING:
            return py::cast(std::string(FFIAny_GetString(any)));
        // ...
    }
}
```

### 4.2 Function Wrapping

**Python Function → PackedFunction**:
- Python function wrapped in `PythonFunctionWrapper`
- Wrapper stored in global registry
- PackedFunction calls wrapper, which calls Python function

### 4.3 Exception Handling

**FFI Errors → Python Exceptions**:
```cpp
if (ret != 0) {
    const char* error = FFI_GetError();
    if (error) {
        throw std::runtime_error(error);
    }
}
```

---

## 5. C++ Wrapper API Implementation

### 5.1 Any Class

**File**: `cpp/include/ffi/any.hpp`

**Key Features**:
- Template constructors for type inference
- Template `cast<T>()` for type-safe conversion
- Copy/move semantics
- RAII for memory management

**Example**:
```cpp
Any any(42);                    // Template constructor
int64_t value = any.cast<int64_t>();  // Template cast
```

### 5.2 ObjectRef Class

**File**: `cpp/include/ffi/object_ref.hpp`

**Key Features**:
- Smart pointer with reference counting
- Copy constructor increments ref count
- Destructor decrements ref count
- RAII for automatic cleanup

**Example**:
```cpp
ObjectRef<MyObject> obj = create_object();
// Automatic reference counting
```

### 5.3 Function Class

**File**: `cpp/include/ffi/function.hpp`

**Key Features**:
- Variadic template `operator()`
- Exception-based error handling
- Type-safe function calling

**Example**:
```cpp
Function func = GetFunction("multiply");
Any result = func(6, 7);  // Variadic template
```

---

## 6. Compiler Infrastructure Implementation

### 6.1 IR Node Implementation

**Base Node**:
- Extends FFIObject
- Contains node_type and name
- Reference counted

**Node Types**:
- **VariableNode**: Variable name and type
- **ConstantNode**: FFIAny value
- **CallNode**: Function name, arguments array
- **FunctionNode**: Parameters, body, return type

**Memory Management**:
- Nodes use reference counting
- Arguments/parameters increment ref count
- Proper cleanup in destructors

### 6.2 IR Module Implementation

**Structure**:
- Array of FunctionNode pointers
- Function count
- Module name

**Operations**:
- `IRModule_AddFunction()`: Adds function, increments ref count
- `IRModule_RemoveFunction()`: Removes function, decrements ref count
- `IRModule_GetFunction()`: Linear search by name

### 6.3 Pass System Implementation

**Pass Creation**:
```c
PassInfo* info = PassInfo_Create("name", opt_level, deps, num_deps, traceable);
Pass* pass = Pass_Create(info, pass_function);
```

**Pass Execution**:
```c
IRModule* result = Pass_Run(pass, module, context);
```

**Pass Manager**:
- Array of Pass pointers
- Sequential execution
- Returns transformed module

---

## 7. Build System Details

### 7.1 CMake Configuration

**Root CMakeLists.txt**:
```cmake
cmake_minimum_required(VERSION 3.15)
project(ffi-prototype VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)
```

**Component CMakeLists.txt**:
- Core: Static library
- Python: PyBind11 module
- C++: Interface library (header-only)
- Compiler: Static library

### 7.2 Compilation Flags

**C Flags**:
- `-Wall -Wextra -Wpedantic`: Warnings
- `-g -O0`: Debug mode
- `-O2`: Release mode

**C++ Flags**:
- Same as C flags
- C++17 standard required

---

## 8. Testing Implementation

### 8.1 Test Structure

**Unit Tests**:
- One test file per component
- Assert-based testing
- Manual test execution

**Integration Tests**:
- Examples serve as integration tests
- End-to-end scenarios
- Cross-language calling

### 8.2 Test Execution

**C Tests**:
```bash
./tests/core/test_ffi_any
```

**C++ Tests**:
```bash
./tests/cpp/test_any
```

**Python Tests**:
```bash
python3 tests/python/test_function_simple.py
```

---

## 9. Implementation Patterns

### 9.1 Error Handling Pattern

**C Functions**:
```c
int function() {
    if (error_condition) {
        FFI_SetError("Error message");
        return -1;
    }
    return 0;
}
```

**C++ Wrapper**:
```cpp
void wrapper() {
    int ret = c_function();
    FFI_CHECK(ret);  // Throws exception on error
}
```

### 9.2 Memory Management Pattern

**Object Creation**:
```c
MyObject* obj = (MyObject*)FFIObject_Create(type, deleter, sizeof(MyObject));
// obj has ref_count = 1
```

**Object Passing**:
```c
FFIObject_IncRef((FFIObject*)obj);  // Increment before passing
// Use object
FFIObject_DecRef((FFIObject*)obj);   // Decrement when done
```

### 9.3 Function Registration Pattern

**C++ Function**:
```cpp
void my_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    // Implementation
}

// Register
FFI_RegisterFunction("my_function", my_function);
```

**Python Function**:
```python
def my_function(*args):
    # Implementation
    return result

# Register
ffi.register_function("my_function", my_function)
```

---

## 10. Performance Optimizations

### 10.1 Stack Allocation

**FFIAny on Stack**:
- Fixed 16-byte size enables stack allocation
- No heap allocation for primitives
- Reduced memory overhead

### 10.2 Reference Counting

**No Copying**:
- Objects passed by reference
- Reference counting instead of copying
- Reduced memory usage

### 10.3 Inlining

**Template Functions**:
- C++ templates enable inlining
- Reduced function call overhead
- Better optimization

---

## 11. Debugging and Troubleshooting

### 11.1 Common Issues

**Issue**: Function not found
- **Cause**: Function not registered
- **Solution**: Check registration before calling

**Issue**: Memory leak
- **Cause**: Missing DecRef
- **Solution**: Ensure all IncRef have matching DecRef

**Issue**: Type conversion error
- **Cause**: Wrong type in FFIAny
- **Solution**: Check type before conversion

### 11.2 Debugging Tools

**Error Messages**:
- Use `FFI_GetError()` to get error messages
- Check error state after each call

**Memory Debugging**:
- Use AddressSanitizer for memory errors
- Check reference counts
- Verify object lifetimes

---

## 12. Code Style Guidelines

### 12.1 Naming Conventions

**C Code**:
- Functions: `FFI_Prefix_FunctionName`
- Types: `FFITypeName`
- Constants: `FFI_CONSTANT_NAME`

**C++ Code**:
- Classes: `ClassName`
- Functions: `functionName`
- Constants: `kConstantName`

**Python Code**:
- Functions: `function_name`
- Classes: `ClassName`
- Constants: `CONSTANT_NAME`

### 12.2 Code Organization

- One function per logical operation
- Clear function names
- Comprehensive comments
- Error handling in all functions

---

## 13. Extension Points

### 13.1 Adding New Types

**Process**:
1. Add type constant to `FFIType` enum
2. Add case to type conversion functions
3. Update getters/setters
4. Add to C++ wrapper
5. Add to Python bindings

### 13.2 Adding New Languages

**Process**:
1. Create binding directory
2. Implement type conversion
3. Implement function wrapping
4. Integrate error handling
5. Create examples

---

## 14. Implementation Checklist

### For New Components

- [ ] Header file with declarations
- [ ] Implementation file
- [ ] Unit tests
- [ ] Documentation
- [ ] Examples (if applicable)
- [ ] Integration with build system

### For New Features

- [ ] Design review
- [ ] Implementation
- [ ] Tests
- [ ] Documentation
- [ ] Examples
- [ ] Integration testing

---

## 15. References

- Core implementation: `ffi/core/`
- Python bindings: `ffi/python/`
- C++ wrapper: `ffi/cpp/`
- Compiler infrastructure: `ffi/compiler/`
