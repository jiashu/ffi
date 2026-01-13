/*
 * Simple example demonstrating FFI core functionality
 */

#include <ffi/ffi_any.h>
#include <ffi/ffi_registry.h>
#include <ffi/ffi_function.h>
#include <ffi/ffi_error.h>
#include <stdio.h>

/* Example function: multiply two integers */
static void multiply_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    if (num_args != 2) {
        FFI_SetError("multiply_function expects 2 arguments");
        return;
    }
    
    int64_t a = FFIAny_GetInt(&args[0]);
    int64_t b = FFIAny_GetInt(&args[1]);
    FFIAny_SetInt(result, a * b);
}

/* Example function: concatenate two strings */
static void concat_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    if (num_args != 2) {
        FFI_SetError("concat_function expects 2 arguments");
        return;
    }
    
    const char* str1 = FFIAny_GetString(&args[0]);
    const char* str2 = FFIAny_GetString(&args[1]);
    
    /* Simple concatenation (in real implementation, would allocate properly) */
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "%s%s", str1 ? str1 : "", str2 ? str2 : "");
    FFIAny_SetString(result, buffer);
}

int main(void) {
    printf("FFI Prototype - Simple Example\n");
    printf("==============================\n\n");
    
    /* Register functions */
    printf("Registering functions...\n");
    FFI_RegisterFunction("multiply", multiply_function);
    FFI_RegisterFunction("concat", concat_function);
    printf("Functions registered.\n\n");
    
    /* Test multiply function */
    printf("Testing multiply function:\n");
    FFIAny args[2];
    FFIAny_SetInt(&args[0], 6);
    FFIAny_SetInt(&args[1], 7);
    
    FFIAny result;
    PackedFunction func = FFI_GetFunction("multiply");
    if (func != NULL) {
        FFI_CallFunction(func, NULL, args, 2, &result);
        printf("  6 * 7 = %ld\n", FFIAny_GetInt(&result));
        FFIAny_Clear(&result);
    }
    FFIAny_Clear(&args[0]);
    FFIAny_Clear(&args[1]);
    
    /* Test concat function */
    printf("\nTesting concat function:\n");
    FFIAny str_args[2];
    FFIAny_SetString(&str_args[0], "Hello, ");
    FFIAny_SetString(&str_args[1], "World!");
    
    func = FFI_GetFunction("concat");
    if (func != NULL) {
        FFI_CallFunction(func, NULL, str_args, 2, &result);
        printf("  \"Hello, \" + \"World!\" = \"%s\"\n", FFIAny_GetString(&result));
        FFIAny_Clear(&result);
    }
    FFIAny_Clear(&str_args[0]);
    FFIAny_Clear(&str_args[1]);
    
    printf("\nExample completed successfully!\n");
    return 0;
}
