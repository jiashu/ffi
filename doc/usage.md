# FFI Prototype - Usage Guide

## 1. Getting Started

### 1.1 Building the Project

```bash
# Clone or navigate to the project
cd ffi

# Create build directory
mkdir build && cd build

# Configure and build
cmake ..
make

# Run tests (optional)
ctest --output-on-failure
```

### 1.2 Installing Dependencies

**Required**:
- CMake 3.15+
- C compiler (GCC 7+ or Clang 8+)
- C++ compiler (GCC 7+ or Clang 8+)
- Python 3.8+

**Automatic**:
- PyBind11 (fetched automatically by CMake)

---

## 2. Using the Core FFI Library (C)

### 2.1 Basic Usage

```c
#include <ffi/ffi_any.h>
#include <ffi/ffi_registry.h>
#include <ffi/ffi_function.h>

// Define a function
void add_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    int64_t a = FFIAny_GetInt(&args[0]);
    int64_t b = FFIAny_GetInt(&args[1]);
    FFIAny_SetInt(result, a + b);
}

// Register the function
FFI_RegisterFunction("add", add_function);

// Get and call the function
PackedFunction func = FFI_GetFunction("add");
FFIAny args[2];
FFIAny_SetInt(&args[0], 10);
FFIAny_SetInt(&args[1], 20);
FFIAny result;
FFI_CallFunction(func, NULL, args, 2, &result);
int64_t sum = FFIAny_GetInt(&result);  // 30
```

### 2.2 Working with Objects

```c
#include <ffi/ffi_object.h>

// Create an object
FFIObject* obj = FFIObject_Create(type_id, deleter, sizeof(MyObject));

// Increment reference (when passing to another component)
FFIObject_IncRef(obj);

// Decrement reference (when done using)
FFIObject_DecRef(obj);  // Frees if count reaches zero
```

### 2.3 Error Handling

```c
#include <ffi/ffi_error.h>

// Set error
if (error_condition) {
    FFI_SetError("Error message");
    return -1;
}

// Check error
const char* error = FFI_GetError();
if (error) {
    printf("Error: %s\n", error);
    FFI_ClearError();
}
```

---

## 3. Using Python Bindings

### 3.1 Basic Usage

```python
import sys
sys.path.insert(0, 'build/python')  # Add build directory to path
import ffi

# Register a Python function
def multiply(x, y):
    return x * y

ffi.register_function("multiply", multiply)

# Get and call the function
func = ffi.get_function("multiply")
result = func(6, 7)  # Returns 42
print(result)
```

### 3.2 Calling C++ Functions from Python

```python
import ffi

# Assuming a C++ function is already registered
func = ffi.get_function("cpp_function")
result = func(arg1, arg2, arg3)
```

### 3.3 Error Handling

```python
import ffi

try:
    func = ffi.get_function("nonexistent")
    result = func(10, 20)
except Exception as e:
    print(f"Error: {e}")

# Check for errors
error = ffi.get_error()
if error:
    print(f"FFI Error: {error}")
    ffi.clear_error()
```

---

## 4. Using C++ Wrapper API

### 4.1 Basic Usage

```cpp
#include <ffi/ffi.hpp>

using namespace ffi;

// Register a function
void my_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    // Implementation
}

RegisterFunction("my_function", my_function);

// Get and call the function
Function func = GetFunction("my_function");
Any result = func(10, 20, 30);  // Variadic arguments
int64_t value = result.cast<int64_t>();
```

### 4.2 Working with Any

```cpp
#include <ffi/any.hpp>

using namespace ffi;

// Create Any from different types
Any any_int(42);
Any any_float(3.14);
Any any_string("hello");
Any any_none(nullptr);

// Type checking
if (any_int.is_int()) {
    int64_t value = any_int.cast<int64_t>();
}

// Type casting
std::string str = any_string.cast<std::string>();
```

### 4.3 Error Handling

```cpp
#include <ffi/exception.hpp>

using namespace ffi;

try {
    Function func = GetFunction("name");
    Any result = func(args...);
} catch (const FFIException& e) {
    std::cerr << "Error: " << e.what() << std::endl;
}

// Using FFI_CHECK macro
FFI_CHECK(RegisterFunction("name", func));  // Throws on error
```

### 4.4 Working with Objects

```cpp
#include <ffi/object_ref.hpp>

using namespace ffi;

// Create object reference
ObjectRef<MyObject> obj = create_object();

// Automatic reference counting
{
    ObjectRef<MyObject> obj2 = obj;  // Ref count incremented
    // Use obj2
}  // Ref count decremented when obj2 goes out of scope

// obj still valid, ref count = 1
```

---

## 5. Using Compiler Infrastructure

### 5.1 Creating IR Modules

```c
#include <ffi/compiler/ir_module.h>
#include <ffi/compiler/ir_nodes.h>

// Create a module
IRModule* module = IRModule_Create("my_module");

// Create a function
FunctionNode* func = FunctionNode_Create("add", 1);  // return type 1 = int

// Add parameters
VariableNode* param1 = VariableNode_Create("a", 1);
VariableNode* param2 = VariableNode_Create("b", 1);
FunctionNode_AddParam(func, param1);
FunctionNode_AddParam(func, param2);

// Create function body
CallNode* call = CallNode_Create("add", 1);
CallNode_AddArg(call, (IRNode*)param1);
CallNode_AddArg(call, (IRNode*)param2);
FunctionNode_SetBody(func, (IRNode*)call);

// Add function to module
IRModule_AddFunction(module, func);

// Cleanup (when done)
IRModule_Destroy(module);
```

### 5.2 Creating Passes

```c
#include <ffi/compiler/pass.h>

// Define pass function
IRModule* my_pass(IRModule* module, void* context) {
    // Transform module
    // ...
    return module;
}

// Create pass
PassInfo* info = PassInfo_Create("my_pass", 0, NULL, 0, 1);
Pass* pass = Pass_Create(info, my_pass);

// Run pass
IRModule* result = Pass_Run(pass, module, NULL);

// Cleanup
Pass_Destroy(pass);  // Also destroys PassInfo
```

### 5.3 Using Pass Manager

```c
#include <ffi/compiler/pass_manager.h>

// Create pass manager
PassManager* manager = PassManager_Create();

// Add passes
PassManager_AddPass(manager, pass1);
PassManager_AddPass(manager, pass2);
PassManager_AddPass(manager, pass3);

// Run all passes
IRModule* result = PassManager_Run(manager, module, NULL);

// Cleanup
PassManager_Destroy(manager);
```

### 5.4 Serializing IR

```c
#include <ffi/compiler/ir_serialize.h>

// Convert module to string
char* str = IRModule_ToString(module);
printf("%s\n", str);

// Free the string
IRModule_FreeString(str);
```

---

## 6. Implementing Compiler Passes

### 6.1 C++ Pass Implementation

```cpp
#include <ffi/compiler/ir_module.h>
#include <ffi/compiler/pass.h>

// Define pass function
IRModule* constant_folding_pass(IRModule* module, void* context) {
    // Implementation
    // 1. Traverse IR nodes
    // 2. Detect constant expressions
    // 3. Evaluate and replace
    // 4. Return transformed module
    return module;
}

// Register as FFI function
extern "C" {
    void constant_folding_pass_ffi(void* handle, FFIAny* args, 
                                    int num_args, FFIAny* result) {
        IRModule* module = (IRModule*)FFIAny_GetPointer(&args[0]);
        IRModule* result_module = constant_folding_pass(module, NULL);
        FFIAny_SetPointer(result, result_module);
    }
}
```

### 6.2 Python Pass Implementation

```python
import ffi

def my_pass(module, context=None):
    """
    Compiler pass implementation.
    
    Args:
        module: IRModule to transform
        context: Optional pass context
        
    Returns:
        Transformed IRModule
    """
    # Implementation
    # 1. Access module functions
    # 2. Transform IR nodes
    # 3. Return transformed module
    return module

# Register pass
ffi.register_function("my_pass", my_pass)
```

---

## 7. Advanced Usage

### 7.1 Cross-Language Function Calls

**Python calling C++**:
```python
import ffi

# C++ function already registered
cpp_func = ffi.get_function("cpp_function")
result = cpp_func(args...)
```

**C++ calling Python**:
```cpp
#include <ffi/ffi.hpp>

// Python function already registered
Function py_func = GetFunction("python_function");
Any result = py_func(args...);
```

### 7.2 Pass Chaining

```c
// Create pass manager
PassManager* manager = PassManager_Create();

// Add passes in order
PassManager_AddPass(manager, print_ir_pass);      // Python
PassManager_AddPass(manager, constant_folding);   // C++
PassManager_AddPass(manager, inlining_pass);      // C++
PassManager_AddPass(manager, dead_code_elim);     // Python
PassManager_AddPass(manager, print_ir_pass);      // Python

// Execute all passes
IRModule* result = PassManager_Run(manager, module, NULL);
```

### 7.3 Custom Object Types

```c
// Define custom object
typedef struct {
    FFIObject header;  // Must be first
    // Custom fields
    int custom_field;
} MyCustomObject;

// Create object
MyCustomObject* obj = (MyCustomObject*)FFIObject_Create(
    MY_OBJECT_TYPE,
    my_deleter,
    sizeof(MyCustomObject)
);

// Use object
obj->custom_field = 42;
```

---

## 8. Best Practices

### 8.1 Memory Management

**DO**:
- Always pair `IncRef` with `DecRef`
- Use `FFIAny_Clear()` for FFIAny with owned strings
- Let objects be destroyed when ref count reaches zero

**DON'T**:
- Don't call `DecRef` more times than `IncRef`
- Don't use objects after `DecRef` (unless you know ref count > 0)
- Don't forget to free strings in FFIAny

### 8.2 Error Handling

**DO**:
- Always check return values
- Use `FFI_GetError()` after operations
- Handle exceptions in C++ and Python

**DON'T**:
- Don't ignore error return values
- Don't forget to clear errors
- Don't assume operations always succeed

### 8.3 Function Registration

**DO**:
- Register functions before use
- Use descriptive function names
- Unregister when no longer needed

**DON'T**:
- Don't register duplicate names
- Don't call unregistered functions
- Don't forget to handle registration errors

---

## 9. Common Patterns

### 9.1 Function Wrapper Pattern

```c
// Wrap a regular C function
int regular_add(int a, int b) {
    return a + b;
}

void wrapped_add(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    int a = (int)FFIAny_GetInt(&args[0]);
    int b = (int)FFIAny_GetInt(&args[1]);
    int sum = regular_add(a, b);
    FFIAny_SetInt(result, sum);
}
```

### 9.2 Pass Pattern

```c
IRModule* transform_pass(IRModule* module, void* context) {
    // 1. Validate input
    if (module == NULL) {
        FFI_SetError("Module is NULL");
        return NULL;
    }
    
    // 2. Transform
    for (int i = 0; i < module->num_functions; i++) {
        // Transform each function
    }
    
    // 3. Return result
    return module;
}
```

### 9.3 Type Conversion Pattern

```cpp
// C++ wrapper for type conversion
template<typename T>
Any to_any(T value) {
    if constexpr (std::is_integral_v<T>) {
        return Any(static_cast<int64_t>(value));
    } else if constexpr (std::is_floating_point_v<T>) {
        return Any(static_cast<double>(value));
    } else if constexpr (std::is_same_v<T, std::string>) {
        return Any(value.c_str());
    }
}
```

---

## 10. Troubleshooting

### 10.1 Common Errors

**Error**: "Function not found"
- **Solution**: Ensure function is registered before calling

**Error**: "Invalid module argument"
- **Solution**: Check that module pointer is valid

**Error**: "Memory leak detected"
- **Solution**: Check reference counting, ensure all IncRef have DecRef

### 10.2 Debugging Tips

1. **Enable Debug Build**: `cmake -DCMAKE_BUILD_TYPE=Debug ..`
2. **Check Error Messages**: Use `FFI_GetError()` after operations
3. **Verify Registration**: Check function exists before calling
4. **Check Reference Counts**: Use `FFIObject_GetRefCount()` for debugging

---

## 11. Examples

See the `examples/` directory for complete working examples:
- `examples/simple_example.c` - Basic C usage
- `examples/cpp/simple_example.cpp` - C++ wrapper usage
- `examples/python/simple_example.py` - Python usage
- `examples/integration_example.cpp` - Compiler pass example

---

## 12. API Reference

### 12.1 Core FFI API

See header files in `core/include/ffi/` for complete API documentation:
- `ffi_any.h` - FFIAny operations
- `ffi_object.h` - Object management
- `ffi_registry.h` - Function registry
- `ffi_function.h` - Function interface
- `ffi_error.h` - Error handling

### 12.2 C++ Wrapper API

See header files in `cpp/include/ffi/`:
- `any.hpp` - Any class
- `object_ref.hpp` - ObjectRef class
- `function.hpp` - Function class
- `exception.hpp` - Exception classes
- `ffi.hpp` - Main header (includes all)

### 12.3 Compiler API

See header files in `compiler/include/ffi/compiler/`:
- `ir_node.h` - Base IR node
- `ir_nodes.h` - Node types
- `ir_module.h` - Module management
- `pass.h` - Pass interface
- `pass_manager.h` - Pass manager
- `ir_serialize.h` - Serialization

---

## 13. Performance Tips

1. **Stack Allocation**: Use stack-allocated FFIAny for temporary values
2. **Reference Counting**: Pass objects by reference, not by copy
3. **Minimize Conversions**: Reduce type conversions in hot paths
4. **Batch Operations**: Group related operations together

---

## 14. Further Reading

- [Requirements Document](requirements.md)
- [Design Document](design.md)
- [Implementation Guide](implementation.md)
- [API Reference](api_reference.md)
