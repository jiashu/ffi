/*
 * Tests for Function Registry
 */

#include <ffi/ffi_registry.h>
#include <ffi/ffi_any.h>
#include <ffi/ffi_error.h>
#include <assert.h>

static void test_add_function(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    /* Simple test function that adds two integers */
    if (num_args != 2) {
        FFI_SetError("test_add_function expects 2 arguments");
        return;
    }
    int64_t a = FFIAny_GetInt(&args[0]);
    int64_t b = FFIAny_GetInt(&args[1]);
    FFIAny_SetInt(result, a + b);
}

static void test_ffi_register_function(void) {
    int result = FFI_RegisterFunction("test_add", test_add_function);
    assert(result == 0);
    
    PackedFunction func = FFI_GetFunction("test_add");
    assert(func != NULL);
    assert(func == test_add_function);
}

static void test_ffi_get_function(void) {
    PackedFunction func = FFI_GetFunction("nonexistent");
    assert(func == NULL);
    
    func = FFI_GetFunction("test_add");
    assert(func != NULL);
}

static void test_ffi_unregister_function(void) {
    int result = FFI_UnregisterFunction("test_add");
    assert(result == 0);
    
    PackedFunction func = FFI_GetFunction("test_add");
    assert(func == NULL);
    
    result = FFI_UnregisterFunction("nonexistent");
    assert(result == -1);
}

static void test_ffi_duplicate_registration(void) {
    int result = FFI_RegisterFunction("test_func", test_add_function);
    assert(result == 0);
    
    result = FFI_RegisterFunction("test_func", test_add_function);
    assert(result == -1);  /* Should fail */
    
    FFI_UnregisterFunction("test_func");
}

int main(void) {
    test_ffi_register_function();
    test_ffi_get_function();
    test_ffi_unregister_function();
    test_ffi_duplicate_registration();
    return 0;
}
