/*
 * Memory Management Utilities Implementation
 */

#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

char* FFI_String_Create(const char* src) {
    if (src == NULL) {
        return NULL;
    }
    size_t len = strlen(src) + 1;
    char* dst = (char*)malloc(len);
    if (dst == NULL) {
        return NULL;
    }
    strcpy(dst, src);
    return dst;
}

char* FFI_String_Copy(const char* src) {
    return FFI_String_Create(src);
}

void FFI_String_Free(char* str) {
    if (str != NULL) {
        free(str);
    }
}
