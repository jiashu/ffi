# FFI Prototype - Troubleshooting Guide

## 1. Common Issues and Solutions

### 1.1 Build Issues

#### Issue: CMake cannot find Python
**Symptoms**: 
```
CMake Error: Could not find Python3
```

**Solutions**:
```bash
# Specify Python executable
cmake .. -DPython3_EXECUTABLE=$(which python3)

# Or install Python development headers
# macOS: Xcode Command Line Tools
# Linux: python3-dev package
```

#### Issue: PyBind11 download fails
**Symptoms**:
```
CMake Error: Failed to download PyBind11
```

**Solutions**:
- Check internet connection
- Verify CMake version (3.15+)
- Try manual PyBind11 installation

#### Issue: Compilation errors
**Symptoms**: Various compilation errors

**Solutions**:
```bash
# Clean build
rm -rf build
mkdir build && cd build
cmake ..
make

# Check compiler version
gcc --version  # Should be 7+
clang --version  # Should be 8+
```

---

### 1.2 Runtime Issues

#### Issue: Function not found
**Symptoms**:
```
Error: Function 'my_function' not found
```

**Solutions**:
1. Verify function is registered before calling
2. Check function name spelling
3. Ensure registration succeeded (check return value)

**Example Fix**:
```c
// Check registration
int ret = FFI_RegisterFunction("my_func", func);
if (ret != 0) {
    printf("Registration failed: %s\n", FFI_GetError());
}

// Verify before calling
PackedFunction func = FFI_GetFunction("my_func");
if (func == NULL) {
    printf("Function not found\n");
    return;
}
```

#### Issue: Python module import fails
**Symptoms**:
```
ImportError: No module named 'ffi'
```

**Solutions**:
```python
# Add build directory to path
import sys
sys.path.insert(0, 'build/python')
import ffi
```

**Or**:
```bash
# Set PYTHONPATH
export PYTHONPATH=$PWD/build/python:$PYTHONPATH
python3 your_script.py
```

#### Issue: Type conversion errors
**Symptoms**:
```
TypeError: Cannot convert type
```

**Solutions**:
1. Check FFIAny type before conversion
2. Verify argument types match expected types
3. Use type checking methods

**Example**:
```cpp
Any any = get_value();
if (any.is_int()) {
    int64_t value = any.cast<int64_t>();
} else {
    // Handle wrong type
}
```

---

### 1.3 Memory Issues

#### Issue: Memory leak
**Symptoms**: Memory usage grows over time

**Solutions**:
1. Ensure all `IncRef` have matching `DecRef`
2. Call `FFIAny_Clear()` for FFIAny with strings
3. Check object lifetimes

**Debugging**:
```c
// Check reference count
int32_t count = FFIObject_GetRefCount(obj);
printf("Ref count: %d\n", count);

// Use AddressSanitizer
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=address" ..
```

#### Issue: Double free or use-after-free
**Symptoms**: Crash or undefined behavior

**Solutions**:
1. Don't call `DecRef` more than `IncRef`
2. Don't use objects after `DecRef` (unless ref count > 0)
3. Use AddressSanitizer to detect

**Example**:
```c
// Correct usage
FFIObject_IncRef(obj);  // Increment
use_object(obj);
FFIObject_DecRef(obj);  // Decrement (matches IncRef)

// Wrong: double DecRef
FFIObject_DecRef(obj);
FFIObject_DecRef(obj);  // ERROR: double free
```

---

### 1.4 Error Handling Issues

#### Issue: Errors not propagating
**Symptoms**: Errors occur but not caught

**Solutions**:
1. Always check return values
2. Check error state after operations
3. Use exception handling in C++/Python

**Example**:
```c
int ret = FFI_RegisterFunction("name", func);
if (ret != 0) {
    const char* error = FFI_GetError();
    if (error) {
        printf("Error: %s\n", error);
        FFI_ClearError();
    }
}
```

#### Issue: Error messages unclear
**Symptoms**: Generic error messages

**Solutions**:
1. Set descriptive error messages
2. Include context in error messages
3. Check error state immediately after operations

---

## 2. Debugging Techniques

### 2.1 Enable Debug Build

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

**Benefits**:
- Debug symbols
- No optimization
- Better error messages

### 2.2 Use AddressSanitizer

```bash
cmake -DCMAKE_CXX_FLAGS="-fsanitize=address -g" ..
make
```

**Benefits**:
- Detects memory errors
- Use-after-free detection
- Buffer overflow detection

### 2.3 Enable Verbose Logging

**Add logging**:
```c
#define DEBUG_FFI 1

#if DEBUG_FFI
#define FFI_DEBUG(fmt, ...) printf("[FFI] " fmt "\n", ##__VA_ARGS__)
#else
#define FFI_DEBUG(fmt, ...)
#endif
```

### 2.4 Check Reference Counts

```c
void debug_ref_count(FFIObject* obj, const char* location) {
    printf("[%s] Ref count: %d\n", location, FFIObject_GetRefCount(obj));
}
```

---

## 3. Performance Issues

### 3.1 Slow Function Calls

**Symptoms**: FFI calls are slower than expected

**Solutions**:
1. Minimize type conversions
2. Use stack allocation for FFIAny
3. Batch operations
4. Profile to find bottlenecks

**Profiling**:
```bash
# Use perf (Linux)
perf record ./your_program
perf report

# Use Instruments (macOS)
instruments -t "Time Profiler" ./your_program
```

### 3.2 High Memory Usage

**Symptoms**: Memory usage higher than expected

**Solutions**:
1. Check for memory leaks
2. Use reference counting (don't copy)
3. Free strings in FFIAny when done
4. Profile memory usage

---

## 4. Platform-Specific Issues

### 4.1 macOS Issues

#### Issue: Python version mismatch
**Symptoms**: Module compiled for different Python version

**Solutions**:
```bash
# Rebuild with correct Python
rm -rf build
cmake .. -DPython3_EXECUTABLE=$(which python3)
make
```

#### Issue: Code signing
**Symptoms**: Library not loading

**Solutions**:
```bash
# Remove quarantine (if needed)
xattr -d com.apple.quarantine build/python/ffi.so
```

### 4.2 Linux Issues

#### Issue: Missing libraries
**Symptoms**: Shared library not found

**Solutions**:
```bash
# Add to LD_LIBRARY_PATH
export LD_LIBRARY_PATH=$PWD/build:$LD_LIBRARY_PATH

# Or install libraries
sudo apt-get install python3-dev  # Debian/Ubuntu
```

### 4.3 Windows Issues

**Note**: Not tested on Windows, but design supports it

**Potential Issues**:
- Path separators
- DLL loading
- Thread-local storage implementation

---

## 5. Compiler-Specific Issues

### 5.1 GCC Issues

#### Issue: C99 features not recognized
**Solutions**:
```cmake
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
```

### 5.2 Clang Issues

#### Issue: Format specifier warnings
**Solutions**:
- Use `%lld` for `int64_t` (not `%ld`)
- Use `%zu` for `size_t`

---

## 6. Getting Help

### 6.1 Debug Information to Collect

When reporting issues, include:
1. Platform (OS, architecture)
2. Compiler version
3. Python version
4. CMake version
5. Error messages
6. Minimal reproduction code

### 6.2 Debug Checklist

- [ ] Clean build attempted
- [ ] Dependencies installed
- [ ] Correct Python version
- [ ] Error messages checked
- [ ] Memory leaks checked
- [ ] Reference counts verified

---

## 7. Known Limitations

### 7.1 Current Limitations

1. **Python Type Constants**: Commented out due to initialization issues
2. **Registry Size**: Fixed at 256 entries (can be increased)
3. **Pass Integration**: Full Python↔C++ pass calling requires additional bindings
4. **Memory Checking**: Valgrind not run (macOS limitation)

### 7.2 Workarounds

1. Type constants: Can be added manually if needed
2. Registry size: Increase `MAX_REGISTRY_SIZE` in `ffi_registry.c`
3. Pass integration: Structure in place, can be enhanced
4. Memory checking: Use AddressSanitizer instead

---

## 8. Best Practices for Avoiding Issues

### 8.1 Memory Management

- Always pair `IncRef` with `DecRef`
- Use RAII in C++ (ObjectRef)
- Clear FFIAny when done
- Check reference counts during development

### 8.2 Error Handling

- Always check return values
- Check error state after operations
- Use exceptions in C++/Python
- Set descriptive error messages

### 8.3 Function Registration

- Register before use
- Check registration success
- Use unique function names
- Unregister when done (if needed)

### 8.4 Testing

- Write unit tests for components
- Test error cases
- Test memory management
- Use AddressSanitizer during development

---

## 9. Diagnostic Commands

### 9.1 Check Build Configuration

```bash
cd build
cmake .. -LAH | grep -i python
cmake .. -LAH | grep -i cxx
```

### 9.2 Verify Installation

```bash
# Check libraries
ls -la build/core/*.a
ls -la build/python/*.so

# Check Python module
python3 -c "import sys; sys.path.insert(0, 'build/python'); import ffi; print('OK')"
```

### 9.3 Run Tests

```bash
cd build
./tests/cpp/test_any
./tests/compiler/test_compiler
```

---

## 10. Contact and Support

For issues:
1. Check this troubleshooting guide
2. Review documentation
3. Check example code
4. Review error messages carefully

---

## 11. FAQ

**Q: Can I use this in production?**  
A: This is a prototype. For production use, additional testing and hardening would be needed.

**Q: How do I add support for another language?**  
A: See the Implementation Guide for adding language bindings.

**Q: Can I extend the IR node types?**  
A: Yes, see the Implementation Guide for adding new node types.

**Q: Is thread-safety guaranteed?**  
A: Basic thread-safety is provided, but full thread-safety would require additional synchronization.

**Q: What's the performance overhead?**  
A: FFI call overhead is minimal (< 1 microsecond for simple functions). See Performance section in Design document.
