/*
 * C++ Wrapper for PackedFunction
 */

#ifndef FFI_FUNCTION_HPP
#define FFI_FUNCTION_HPP

#include <ffi/ffi_function.h>
#include <ffi/ffi_registry.h>
#include <ffi/ffi_error.h>
#include <ffi/any.hpp>
#include <ffi/exception.hpp>
#include <string>
#include <vector>
#include <functional>
#include <memory>
#include <map>

namespace ffi {

class Function {
public:
    // Constructor from PackedFunction
    explicit Function(PackedFunction func) : func_(func), handle_(nullptr) {}
    
    // Constructor from PackedFunction with handle
    Function(PackedFunction func, void* handle) : func_(func), handle_(handle) {}
    
    // Default constructor (null function)
    Function() : func_(nullptr), handle_(nullptr) {}
    
    // Copy constructor
    Function(const Function& other) = default;
    
    // Move constructor
    Function(Function&& other) noexcept = default;
    
    // Assignment
    Function& operator=(const Function& other) = default;
    Function& operator=(Function&& other) noexcept = default;
    
    // Call function with Any arguments
    Any call(const std::vector<Any>& args) const {
        if (!func_) {
            throw FFIException("Function is null");
        }
        
        // Convert Any vector to FFIAny array
        std::vector<FFIAny> ffi_args;
        ffi_args.reserve(args.size());
        for (const auto& arg : args) {
            ffi_args.push_back(arg.get_ffi_any());
        }
        
        // Prepare result
        FFIAny result;
        FFI_ClearError();
        
        // Call function
        int ret = FFI_CallFunction(func_, handle_, ffi_args.data(), ffi_args.size(), &result);
        
        if (ret != 0) {
            throw FFIException::from_last_error();
        }
        
        // Convert result back to Any
        return Any(result);
    }
    
    // Call function with variadic arguments (template)
    template<typename... Args>
    Any operator()(Args&&... args) const {
        std::vector<Any> any_args;
        (any_args.emplace_back(std::forward<Args>(args)), ...);
        return call(any_args);
    }
    
    // Check if function is valid
    bool is_valid() const {
        return func_ != nullptr;
    }
    
    // Get underlying PackedFunction
    PackedFunction get_packed_function() const {
        return func_;
    }
    
    // Get handle
    void* get_handle() const {
        return handle_;
    }

private:
    PackedFunction func_;
    void* handle_;
};

// Helper function to register a C++ function
template<typename Func>
int RegisterFunction(const std::string& name, Func func) {
    // Create a wrapper that converts the function to PackedFunction
    static std::map<std::string, std::function<void(void*, FFIAny*, int, FFIAny*)>> function_storage;
    
    auto wrapper = [func](void* /*handle*/, FFIAny* /*args*/, int /*num_args*/, FFIAny* /*result*/) {
        // This is a simplified version - in practice, we'd need more sophisticated
        // type deduction and argument unpacking
        // For now, this is a placeholder that shows the concept
        FFI_SetError("Template function registration not fully implemented");
    };
    
    function_storage[name] = wrapper;
    
    // Register with C registry
    auto packed_func = [name](void* handle, FFIAny* args, int num_args, FFIAny* result) {
        auto it = function_storage.find(name);
        if (it != function_storage.end()) {
            it->second(handle, args, num_args, result);
        } else {
            FFI_SetError(("Function not found: " + name).c_str());
        }
    };
    
    return FFI_RegisterFunction(name.c_str(), packed_func);
}

// Specialized registration for simple function types
inline int RegisterFunction(const std::string& name, PackedFunction func) {
    return FFI_RegisterFunction(name.c_str(), func);
}

// Get function from registry
inline Function GetFunction(const std::string& name) {
    PackedFunction func = FFI_GetFunction(name.c_str());
    if (func == nullptr) {
        throw FFIException("Function not found: " + name);
    }
    return Function(func);
}

// Unregister function
inline int UnregisterFunction(const std::string& name) {
    return FFI_UnregisterFunction(name.c_str());
}

} // namespace ffi

#endif // FFI_FUNCTION_HPP
