/*
 * Tests for PackedFunction Invocation
 */

#include <ffi/ffi_function.h>
#include <ffi/ffi_registry.h>
#include <ffi/ffi_any.h>
#include <ffi/ffi_error.h>
#include <assert.h>

static void test_add_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    if (num_args != 2) {
        FFI_SetError("test_add_function expects 2 arguments");
        return;
    }
    int64_t a = FFIAny_GetInt(&args[0]);
    int64_t b = FFIAny_GetInt(&args[1]);
    FFIAny_SetInt(result, a + b);
}

static void test_ffi_call_function(void) {
    /* Register function */
    FFI_RegisterFunction("add", test_add_function);
    
    /* Prepare arguments */
    FFIAny args[2];
    FFIAny_SetInt(&args[0], 10);
    FFIAny_SetInt(&args[1], 20);
    
    /* Call function */
    FFIAny result;
    PackedFunction func = FFI_GetFunction("add");
    assert(func != NULL);
    
    int ret = FFI_CallFunction(func, NULL, args, 2, &result);
    assert(ret == 0);
    assert(FFIAny_GetType(&result) == FFI_TYPE_INT);
    assert(FFIAny_GetInt(&result) == 30);
    
    /* Cleanup */
    FFIAny_Clear(&args[0]);
    FFIAny_Clear(&args[1]);
    FFIAny_Clear(&result);
    FFI_UnregisterFunction("add");
}

static void test_ffi_call_function_error(void) {
    /* Register function that will error */
    FFI_RegisterFunction("error_func", test_add_function);
    
    /* Call with wrong number of arguments */
    FFIAny args[1];
    FFIAny_SetInt(&args[0], 10);
    FFIAny result;
    
    PackedFunction func = FFI_GetFunction("error_func");
    int ret = FFI_CallFunction(func, NULL, args, 1, &result);
    assert(ret == -1);  /* Should return error */
    assert(FFI_GetError() != NULL);
    
    /* Cleanup */
    FFIAny_Clear(&args[0]);
    FFI_UnregisterFunction("error_func");
}

int main(void) {
    test_ffi_call_function();
    test_ffi_call_function_error();
    return 0;
}
