/*
 * Tests for FFIAny
 */

#include <ffi/ffi_any.h>
#include <assert.h>
#include <string.h>

static void test_ffi_any_int(void) {
    FFIAny any;
    
    FFIAny_SetInt(&any, 42);
    assert(FFIAny_GetType(&any) == FFI_TYPE_INT);
    assert(FFIAny_GetInt(&any) == 42);
    
    FFIAny_SetInt(&any, -100);
    assert(FFIAny_GetInt(&any) == -100);
    
    FFIAny_Clear(&any);
    assert(FFIAny_GetType(&any) == FFI_TYPE_NONE);
}

static void test_ffi_any_float(void) {
    FFIAny any;
    
    FFIAny_SetFloat(&any, 3.14);
    assert(FFIAny_GetType(&any) == FFI_TYPE_FLOAT);
    assert(FFIAny_GetFloat(&any) == 3.14);
    
    FFIAny_SetFloat(&any, -0.5);
    assert(FFIAny_GetFloat(&any) == -0.5);
    
    FFIAny_Clear(&any);
}

static void test_ffi_any_string(void) {
    FFIAny any;
    
    FFIAny_SetString(&any, "hello");
    assert(FFIAny_GetType(&any) == FFI_TYPE_STRING);
    assert(strcmp(FFIAny_GetString(&any), "hello") == 0);
    
    FFIAny_SetString(&any, "world");
    assert(strcmp(FFIAny_GetString(&any), "world") == 0);
    
    FFIAny_Clear(&any);
}

static void test_ffi_any_pointer(void) {
    FFIAny any;
    int value = 42;
    
    FFIAny_SetPointer(&any, &value);
    assert(FFIAny_GetType(&any) == FFI_TYPE_POINTER);
    assert(FFIAny_GetPointer(&any) == &value);
    
    FFIAny_Clear(&any);
}

static void test_ffi_any_none(void) {
    FFIAny any;
    
    FFIAny_SetNone(&any);
    assert(FFIAny_GetType(&any) == FFI_TYPE_NONE);
    
    FFIAny_Clear(&any);
}

int main(void) {
    test_ffi_any_int();
    test_ffi_any_float();
    test_ffi_any_string();
    test_ffi_any_pointer();
    test_ffi_any_none();
    return 0;
}
