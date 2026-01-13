# FFI Prototype - API Reference

## 1. Core FFI API (C)

### 1.1 FFIAny API

#### Types

```c
typedef enum {
    FFI_TYPE_NONE = 0,
    FFI_TYPE_INT = 1,
    FFI_TYPE_FLOAT = 2,
    FFI_TYPE_STRING = 3,
    FFI_TYPE_OBJECT = 4,
    FFI_TYPE_FUNCTION = 5,
    FFI_TYPE_POINTER = 6
} FFIType;

typedef struct {
    int32_t type_id;
    union {
        int64_t int_val;
        double float_val;
        void* ptr;
        struct {
            char* data;
            size_t size;
        } str;
    } value;
} FFIAny;
```

#### Functions

**Getters**:
```c
int64_t FFIAny_GetInt(const FFIAny* any);
double FFIAny_GetFloat(const FFIAny* any);
const char* FFIAny_GetString(const FFIAny* any);
void* FFIAny_GetPointer(const FFIAny* any);
int32_t FFIAny_GetType(const FFIAny* any);
```

**Setters**:
```c
void FFIAny_SetNone(FFIAny* any);
void FFIAny_SetInt(FFIAny* any, int64_t value);
void FFIAny_SetFloat(FFIAny* any, double value);
void FFIAny_SetString(FFIAny* any, const char* value);
void FFIAny_SetPointer(FFIAny* any, void* value);
void FFIAny_SetObject(FFIAny* any, void* object);
void FFIAny_SetFunction(FFIAny* any, void* function);
```

**Utilities**:
```c
void FFIAny_Clear(FFIAny* any);  // Clear and free owned resources
```

---

### 1.2 FFIObject API

#### Types

```c
typedef struct FFIObject {
    int32_t ref_count;
    FFIObjectType type_id;
    FFIObjectDeleter deleter;
} FFIObject;

typedef void (*FFIObjectDeleter)(FFIObject* obj);
```

#### Functions

```c
FFIObject* FFIObject_Create(FFIObjectType type_id, 
                             FFIObjectDeleter deleter, 
                             size_t size);
void FFIObject_IncRef(FFIObject* obj);
void FFIObject_DecRef(FFIObject* obj);
int32_t FFIObject_GetRefCount(const FFIObject* obj);
FFIObjectType FFIObject_GetType(const FFIObject* obj);
```

---

### 1.3 Function Registry API

#### Types

```c
typedef void (*PackedFunction)(void* handle, 
                                FFIAny* args, 
                                int num_args, 
                                FFIAny* result);
```

#### Functions

```c
int FFI_RegisterFunction(const char* name, PackedFunction func);
PackedFunction FFI_GetFunction(const char* name);
int FFI_UnregisterFunction(const char* name);
int FFI_CallFunction(PackedFunction func, 
                     void* handle, 
                     FFIAny* args, 
                     int num_args, 
                     FFIAny* result);
```

---

### 1.4 Error Handling API

```c
int FFI_SetError(const char* message);
const char* FFI_GetError(void);
void FFI_ClearError(void);
```

---

## 2. Python API

### 2.1 Module: `ffi`

#### Functions

```python
# Function registration
int register_function(str name, callable func) -> int
# Returns 0 on success, -1 on error

# Function retrieval
Function get_function(str name) -> Function | None
# Returns Function object or None if not found

# Function unregistration
int unregister_function(str name) -> int
# Returns 0 on success, -1 on error

# Error handling
str get_error() -> str
# Returns error message or empty string

void clear_error()
# Clears error state
```

#### Classes

**Function**:
```python
class Function:
    def __call__(self, *args) -> Any
    # Call the function with variadic arguments
    
    def call(self, *args) -> Any
    # Same as __call__
```

**Any** (Basic):
```python
class Any:
    def get_type(self) -> int
    def get_int(self) -> int
    def get_float(self) -> float
    def get_string(self) -> str
```

---

## 3. C++ Wrapper API

### 3.1 Namespace: `ffi`

### 3.2 Any Class

```cpp
class Any {
public:
    // Constructors
    Any();
    Any(int64_t value);
    Any(double value);
    Any(const char* value);
    Any(const std::string& value);
    Any(std::nullptr_t);
    
    // Copy/Move
    Any(const Any& other);
    Any(Any&& other) noexcept;
    Any& operator=(const Any& other);
    Any& operator=(Any&& other) noexcept;
    
    // Type checking
    int32_t type() const;
    bool is_none() const;
    bool is_int() const;
    bool is_float() const;
    bool is_string() const;
    bool is_object() const;
    bool is_function() const;
    bool is_pointer() const;
    
    // Type casting
    template<typename T>
    T cast() const;
    
    // Access underlying FFIAny
    const FFIAny& get_ffi_any() const;
    FFIAny& get_ffi_any();
};
```

### 3.3 ObjectRef Class

```cpp
template<typename T = FFIObject>
class ObjectRef {
public:
    ObjectRef();
    explicit ObjectRef(T* obj);
    ObjectRef(const ObjectRef& other);
    ObjectRef(ObjectRef&& other) noexcept;
    ~ObjectRef();
    
    ObjectRef& operator=(const ObjectRef& other);
    ObjectRef& operator=(ObjectRef&& other) noexcept;
    
    T* get() const;
    T* operator->() const;
    T& operator*() const;
    explicit operator bool() const;
    
    bool is_null() const;
    int32_t ref_count() const;
    int32_t type() const;
    
    T* release();
    void reset();
    void reset(T* obj);
};
```

### 3.4 Function Class

```cpp
class Function {
public:
    Function();
    explicit Function(PackedFunction func);
    Function(PackedFunction func, void* handle);
    
    // Call function
    Any call(const std::vector<Any>& args) const;
    
    // Variadic template call
    template<typename... Args>
    Any operator()(Args&&... args) const;
    
    bool is_valid() const;
    PackedFunction get_packed_function() const;
    void* get_handle() const;
};
```

### 3.5 Exception Classes

```cpp
class FFIException : public std::runtime_error {
public:
    explicit FFIException(const std::string& message);
    explicit FFIException(const char* message);
    static FFIException from_last_error();
};

// Macro for error checking
#define FFI_CHECK(ret) /* throws on error */
```

### 3.6 Registry Functions

```cpp
// Register function
int RegisterFunction(const std::string& name, PackedFunction func);
template<typename Func>
int RegisterFunction(const std::string& name, Func func);

// Get function
Function GetFunction(const std::string& name);

// Unregister function
int UnregisterFunction(const std::string& name);
```

---

## 4. Compiler API

### 4.1 IR Node API

#### Base Node

```c
typedef struct IRNode {
    FFIObject header;
    IRNodeType node_type;
    char* name;
} IRNode;

IRNode* IRNode_Create(IRNodeType node_type, const char* name);
void IRNode_Destroy(IRNode* node);
IRNodeType IRNode_GetType(const IRNode* node);
const char* IRNode_GetName(const IRNode* node);
void IRNode_SetName(IRNode* node, const char* name);
```

#### Node Types

**VariableNode**:
```c
VariableNode* VariableNode_Create(const char* name, int32_t type);
void VariableNode_Destroy(VariableNode* node);
```

**ConstantNode**:
```c
ConstantNode* ConstantNode_Create(const FFIAny* value);
void ConstantNode_Destroy(ConstantNode* node);
```

**CallNode**:
```c
CallNode* CallNode_Create(const char* func_name, int32_t return_type);
void CallNode_AddArg(CallNode* node, IRNode* arg);
void CallNode_Destroy(CallNode* node);
```

**FunctionNode**:
```c
FunctionNode* FunctionNode_Create(const char* name, int32_t return_type);
void FunctionNode_AddParam(FunctionNode* node, VariableNode* param);
void FunctionNode_SetBody(FunctionNode* node, IRNode* body);
void FunctionNode_Destroy(FunctionNode* node);
```

---

### 4.2 IR Module API

```c
IRModule* IRModule_Create(const char* name);
void IRModule_Destroy(IRModule* module);
int IRModule_AddFunction(IRModule* module, FunctionNode* func);
int IRModule_RemoveFunction(IRModule* module, const char* func_name);
FunctionNode* IRModule_GetFunction(const IRModule* module, const char* func_name);
const char* IRModule_GetName(const IRModule* module);
int IRModule_GetNumFunctions(const IRModule* module);
```

---

### 4.3 Pass API

```c
typedef IRModule* (*PassFunction)(IRModule* module, void* context);

PassInfo* PassInfo_Create(const char* name, 
                          int opt_level, 
                          const char** required, 
                          int num_required, 
                          int traceable);
void PassInfo_Destroy(PassInfo* info);

Pass* Pass_Create(PassInfo* info, PassFunction func);
void Pass_Destroy(Pass* pass);
IRModule* Pass_Run(Pass* pass, IRModule* module, void* context);
const PassInfo* Pass_GetInfo(const Pass* pass);
```

---

### 4.4 Pass Manager API

```c
PassManager* PassManager_Create(void);
void PassManager_Destroy(PassManager* manager);
int PassManager_AddPass(PassManager* manager, Pass* pass);
IRModule* PassManager_Run(PassManager* manager, IRModule* module, void* context);
int PassManager_GetNumPasses(const PassManager* manager);
```

---

### 4.5 Serialization API

```c
char* IRModule_ToString(const IRModule* module);
void IRModule_FreeString(char* str);
```

---

## 5. Type Reference

### 5.1 FFIAny Type IDs

| Type ID | Constant | Description |
|---------|----------|-------------|
| 0 | `FFI_TYPE_NONE` | Null/none value |
| 1 | `FFI_TYPE_INT` | 64-bit integer |
| 2 | `FFI_TYPE_FLOAT` | 64-bit float (double) |
| 3 | `FFI_TYPE_STRING` | String (owned) |
| 4 | `FFI_TYPE_OBJECT` | Object reference |
| 5 | `FFI_TYPE_FUNCTION` | Function reference |
| 6 | `FFI_TYPE_POINTER` | Opaque pointer |

### 5.2 IR Node Types

| Type ID | Constant | Description |
|---------|----------|-------------|
| 1 | `IR_NODE_VARIABLE` | Variable node |
| 2 | `IR_NODE_CONSTANT` | Constant node |
| 3 | `IR_NODE_CALL` | Call node |
| 4 | `IR_NODE_FUNCTION` | Function node |

---

## 6. Error Codes

### 6.1 Return Values

- `0`: Success
- `-1`: Error (check `FFI_GetError()` for message)

### 6.2 Common Errors

- "Function not found in registry"
- "Registry full"
- "Function already registered"
- "Invalid module argument"
- "Module is NULL"

---

## 7. Memory Management

### 7.1 Ownership Rules

**FFIAny**:
- Strings are owned by FFIAny
- Call `FFIAny_Clear()` to free owned resources
- Don't free strings manually

**FFIObject**:
- Objects are reference counted
- Caller receives ownership (ref_count = 1)
- Increment ref count when sharing
- Decrement ref count when done

**IR Nodes**:
- Nodes are reference counted
- Parent nodes own child nodes
- Module owns functions
- Functions own parameters and body

---

## 8. Thread Safety

### 8.1 Thread-Safe Operations

- Function registry (basic implementation)
- Error handling (TLS-based)
- Object reference counting (atomic operations recommended for production)

### 8.2 Not Thread-Safe

- Module modification
- Pass execution (should be single-threaded)
- IR node modification

---

## 9. Examples

See `examples/` directory for complete API usage examples.

---

## 10. Version Information

**API Version**: 0.1.0  
**C Standard**: C99  
**C++ Standard**: C++17  
**Python Version**: 3.8+
