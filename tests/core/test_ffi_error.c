/*
 * Tests for Error Handling
 */

#include <ffi/ffi_error.h>
#include <assert.h>
#include <string.h>

static void test_ffi_set_get_error(void) {
    FFI_ClearError();
    assert(FFI_GetError() == NULL);
    
    FFI_SetError("Test error message");
    const char* error = FFI_GetError();
    assert(error != NULL);
    assert(strcmp(error, "Test error message") == 0);
    
    FFI_ClearError();
    assert(FFI_GetError() == NULL);
}

static void test_ffi_error_return_value(void) {
    int result = FFI_SetError("Error");
    assert(result == -1);
}

int main(void) {
    test_ffi_set_get_error();
    test_ffi_error_return_value();
    return 0;
}
