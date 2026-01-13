/*
 * Memory Management Utilities
 */

#ifndef FFI_MEMORY_H
#define FFI_MEMORY_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* String utilities */
char* FFI_String_Create(const char* src);
char* FFI_String_Copy(const char* src);
void FFI_String_Free(char* str);

#ifdef __cplusplus
}
#endif

#endif /* FFI_MEMORY_H */
