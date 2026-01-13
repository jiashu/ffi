/*
 * PackedFunction Implementation
 */

#include <ffi/ffi_function.h>
#include <ffi/ffi_error.h>

int FFI_CallFunction(PackedFunction func, void* handle, FFIAny* args, int num_args, FFIAny* result) {
    if (func == NULL) {
        FFI_SetError("Function pointer is NULL");
        return -1;
    }
    
    /* Clear any previous error */
    FFI_ClearError();
    
    /* Call the function */
    func(handle, args, num_args, result);
    
    /* Check if an error was set */
    if (FFI_GetError() != NULL) {
        return -1;
    }
    
    return 0;
}
