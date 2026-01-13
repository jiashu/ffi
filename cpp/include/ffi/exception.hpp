/*
 * C++ Exception classes for FFI
 */

#ifndef FFI_EXCEPTION_HPP
#define FFI_EXCEPTION_HPP

#include <ffi/ffi_error.h>
#include <stdexcept>
#include <string>

namespace ffi {

class FFIException : public std::runtime_error {
public:
    explicit FFIException(const std::string& message)
        : std::runtime_error(message) {}
    
    explicit FFIException(const char* message)
        : std::runtime_error(message ? std::string(message) : "Unknown FFI error") {}
    
    static FFIException from_last_error() {
        const char* error = FFI_GetError();
        if (error) {
            return FFIException(error);
        }
        return FFIException("Unknown FFI error");
    }
};

// Helper macro to check FFI return values and throw on error
#define FFI_CHECK(ret) \
    do { \
        if ((ret) != 0) { \
            throw ffi::FFIException::from_last_error(); \
        } \
    } while (0)

} // namespace ffi

#endif // FFI_EXCEPTION_HPP
