/*
 * Tests for C++ Function wrapper
 */

#include <ffi/function.hpp>
#include <ffi/any.hpp>
#include <cassert>
#include <iostream>

using namespace ffi;

// Test function: add two integers
void test_add_function(void* /*handle*/, FFIAny* args, int num_args, FFIAny* result) {
    if (num_args != 2) {
        FFI_SetError("test_add expects 2 arguments");
        return;
    }
    int64_t a = FFIAny_GetInt(&args[0]);
    int64_t b = FFIAny_GetInt(&args[1]);
    FFIAny_SetInt(result, a + b);
}

void test_function_registration() {
    // Register function
    int ret = RegisterFunction("test_add", test_add_function);
    assert(ret == 0);
    
    // Get function
    Function func = GetFunction("test_add");
    assert(func.is_valid());
    
    // Call function
    Any result = func(10, 20);
    assert(result.is_int());
    assert(result.cast<int64_t>() == 30);
    
    std::cout << "Function registration test passed\n";
}

void test_function_call() {
    Function func = GetFunction("test_add");
    
    // Call with vector
    std::vector<Any> args;
    args.emplace_back(15);
    args.emplace_back(25);
    Any result = func.call(args);
    assert(result.cast<int64_t>() == 40);
    
    std::cout << "Function call test passed\n";
}

void test_function_not_found() {
    try {
        (void)GetFunction("nonexistent");
        assert(false && "Should have thrown exception");
    } catch (const FFIException& e) {
        assert(std::string(e.what()).find("not found") != std::string::npos);
        std::cout << "Function not found test passed\n";
    }
}

int main() {
    test_function_registration();
    test_function_call();
    test_function_not_found();
    
    std::cout << "All function tests passed!\n";
    return 0;
}
