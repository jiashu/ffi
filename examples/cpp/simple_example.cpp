/*
 * Simple example demonstrating FFI C++ wrapper API
 */

#include <ffi/ffi.hpp>
#include <iostream>
#include <vector>

using namespace ffi;

// Example function: multiply two integers
void multiply_function(void* /*handle*/, FFIAny* args, int num_args, FFIAny* result) {
    if (num_args != 2) {
        FFI_SetError("multiply expects 2 arguments");
        return;
    }
    int64_t a = FFIAny_GetInt(&args[0]);
    int64_t b = FFIAny_GetInt(&args[1]);
    FFIAny_SetInt(result, a * b);
}

int main() {
    std::cout << "FFI Prototype - C++ Example\n";
    std::cout << "===========================\n\n";
    
    try {
        // Register a function
        std::cout << "Registering multiply function...\n";
        RegisterFunction("multiply", multiply_function);
        std::cout << "Function registered.\n\n";
        
        // Get the function
        Function func = GetFunction("multiply");
        
        // Call function using operator()
        std::cout << "Testing multiply function:\n";
        Any result = func(6, 7);
        std::cout << "  6 * 7 = " << result.cast<int64_t>() << "\n\n";
        
        // Call function with vector
        std::cout << "Testing with vector arguments:\n";
        std::vector<Any> args;
        args.emplace_back(10);
        args.emplace_back(5);
        result = func.call(args);
        std::cout << "  10 * 5 = " << result.cast<int64_t>() << "\n\n";
        
        // Test Any type operations
        std::cout << "Testing Any type operations:\n";
        Any any_int(42);
        Any any_float(3.14);
        Any any_string("hello");
        
        std::cout << "  int: " << any_int.cast<int64_t>() << "\n";
        std::cout << "  float: " << any_float.cast<double>() << "\n";
        std::cout << "  string: " << any_string.cast<std::string>() << "\n\n";
        
        std::cout << "Example completed successfully!\n";
        
    } catch (const FFIException& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
