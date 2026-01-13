/*
 * Function Registry - Central registry for PackedFunctions
 */

#ifndef FFI_REGISTRY_H
#define FFI_REGISTRY_H

#include <ffi/ffi_any.h>
#include <ffi/ffi_function.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Register a function with a name */
int FFI_RegisterFunction(const char* name, PackedFunction func);

/* Get a function by name (returns NULL if not found) */
PackedFunction FFI_GetFunction(const char* name);

/* Unregister a function by name */
int FFI_UnregisterFunction(const char* name);

#ifdef __cplusplus
}
#endif

#endif /* FFI_REGISTRY_H */
