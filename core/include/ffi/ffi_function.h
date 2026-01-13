/*
 * PackedFunction - Type-erased function interface
 */

#ifndef FFI_FUNCTION_H
#define FFI_FUNCTION_H

#include <ffi/ffi_any.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 
 * PackedFunction - Type-erased function signature
 * 
 * Parameters:
 *   handle - Closure handle (for capturing context)
 *   args - Array of FFIAny arguments
 *   num_args - Number of arguments
 *   result - Output result (single FFIAny)
 */
typedef void (*PackedFunction)(void* handle, FFIAny* args, int num_args, FFIAny* result);

/* Helper function to call a PackedFunction */
int FFI_CallFunction(PackedFunction func, void* handle, FFIAny* args, int num_args, FFIAny* result);

#ifdef __cplusplus
}
#endif

#endif /* FFI_FUNCTION_H */
