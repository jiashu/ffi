/*
 * Tests for C++ Exception handling
 */

#include <ffi/exception.hpp>
#include <ffi/ffi_error.h>
#include <cassert>
#include <iostream>

using namespace ffi;

void test_ffi_exception() {
    try {
        FFI_SetError("Test error message");
        throw FFIException::from_last_error();
    } catch (const FFIException& e) {
        assert(std::string(e.what()) == "Test error message");
        std::cout << "Exception test passed: " << e.what() << "\n";
    }
}

void test_ffi_check_macro() {
    try {
        FFI_SetError("Error for macro test");
        FFI_CHECK(-1);  // Should throw
        assert(false && "Should have thrown exception");
    } catch (const FFIException& e) {
        assert(std::string(e.what()) == "Error for macro test");
        std::cout << "FFI_CHECK macro test passed\n";
    }
    
    // Test success case
    FFI_ClearError();
    FFI_CHECK(0);  // Should not throw
    std::cout << "FFI_CHECK success case passed\n";
}

int main() {
    test_ffi_exception();
    test_ffi_check_macro();
    
    std::cout << "All exception tests passed!\n";
    return 0;
}
