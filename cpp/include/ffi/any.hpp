/*
 * C++ Wrapper for FFIAny
 * Provides a type-safe, convenient C++ interface
 */

#ifndef FFI_ANY_HPP
#define FFI_ANY_HPP

#include <ffi/ffi_any.h>
#include <string>
#include <type_traits>

namespace ffi {

class Any {
public:
    // Default constructor (creates None)
    Any() {
        FFIAny_SetNone(&any_);
    }
    
    // Copy constructor
    Any(const Any& other) {
        copy_from(other);
    }
    
    // Move constructor
    Any(Any&& other) noexcept {
        any_ = other.any_;
        FFIAny_SetNone(&other.any_);  // Clear source
    }
    
    // Destructor
    ~Any() {
        FFIAny_Clear(&any_);
    }
    
    // Assignment operator
    Any& operator=(const Any& other) {
        if (this != &other) {
            FFIAny_Clear(&any_);
            copy_from(other);
        }
        return *this;
    }
    
    // Move assignment
    Any& operator=(Any&& other) noexcept {
        if (this != &other) {
            FFIAny_Clear(&any_);
            any_ = other.any_;
            FFIAny_SetNone(&other.any_);
        }
        return *this;
    }
    
    // Template constructors for different types
    Any(int64_t value) {
        FFIAny_SetInt(&any_, value);
    }
    
    Any(int32_t value) {
        FFIAny_SetInt(&any_, static_cast<int64_t>(value));
    }
    
    Any(double value) {
        FFIAny_SetFloat(&any_, value);
    }
    
    Any(float value) {
        FFIAny_SetFloat(&any_, static_cast<double>(value));
    }
    
    Any(const char* value) {
        FFIAny_SetString(&any_, value);
    }
    
    Any(const std::string& value) {
        FFIAny_SetString(&any_, value.c_str());
    }
    
    Any(std::nullptr_t) {
        FFIAny_SetNone(&any_);
    }
    
    // Constructor from FFIAny (for internal use)
    explicit Any(const FFIAny& ffi_any) {
        copy_from_ffi_any(ffi_any);
    }
    
    // Template cast method
    template<typename T>
    T cast() const {
        if constexpr (std::is_same_v<T, int64_t> || std::is_same_v<T, int32_t>) {
            return static_cast<T>(FFIAny_GetInt(&any_));
        } else if constexpr (std::is_same_v<T, double> || std::is_same_v<T, float>) {
            return static_cast<T>(FFIAny_GetFloat(&any_));
        } else if constexpr (std::is_same_v<T, std::string>) {
            const char* str = FFIAny_GetString(&any_);
            return str ? std::string(str) : std::string("");
        } else if constexpr (std::is_same_v<T, const char*>) {
            return FFIAny_GetString(&any_);
        } else if constexpr (std::is_same_v<T, void*>) {
            return FFIAny_GetPointer(&any_);
        } else {
            static_assert(std::is_same_v<T, void>, "Unsupported type for cast");
        }
    }
    
    // Type checking methods
    int32_t type() const {
        return FFIAny_GetType(&any_);
    }
    
    bool is_none() const {
        return type() == FFI_TYPE_NONE;
    }
    
    bool is_int() const {
        return type() == FFI_TYPE_INT;
    }
    
    bool is_float() const {
        return type() == FFI_TYPE_FLOAT;
    }
    
    bool is_string() const {
        return type() == FFI_TYPE_STRING;
    }
    
    bool is_object() const {
        return type() == FFI_TYPE_OBJECT;
    }
    
    bool is_function() const {
        return type() == FFI_TYPE_FUNCTION;
    }
    
    bool is_pointer() const {
        return type() == FFI_TYPE_POINTER;
    }
    
    // Get underlying FFIAny (for advanced usage)
    const FFIAny& get_ffi_any() const {
        return any_;
    }
    
    FFIAny& get_ffi_any() {
        return any_;
    }

private:
    FFIAny any_;
    
    void copy_from(const Any& other) {
        copy_from_ffi_any(other.any_);
    }
    
    void copy_from_ffi_any(const FFIAny& ffi_any) {
        int32_t type = FFIAny_GetType(&ffi_any);
        switch (type) {
            case FFI_TYPE_NONE:
                FFIAny_SetNone(&any_);
                break;
            case FFI_TYPE_INT:
                FFIAny_SetInt(&any_, FFIAny_GetInt(&ffi_any));
                break;
            case FFI_TYPE_FLOAT:
                FFIAny_SetFloat(&any_, FFIAny_GetFloat(&ffi_any));
                break;
            case FFI_TYPE_STRING: {
                const char* str = FFIAny_GetString(&ffi_any);
                if (str) {
                    FFIAny_SetString(&any_, str);
                } else {
                    FFIAny_SetNone(&any_);
                }
                break;
            }
            case FFI_TYPE_OBJECT:
                FFIAny_SetObject(&any_, FFIAny_GetPointer(&ffi_any));
                break;
            case FFI_TYPE_FUNCTION:
                FFIAny_SetFunction(&any_, FFIAny_GetPointer(&ffi_any));
                break;
            case FFI_TYPE_POINTER:
                FFIAny_SetPointer(&any_, FFIAny_GetPointer(&ffi_any));
                break;
            default:
                FFIAny_SetNone(&any_);
                break;
        }
    }
};

} // namespace ffi

#endif // FFI_ANY_HPP
