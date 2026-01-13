/*
 * FFIAny Implementation
 */

#include <ffi/ffi_any.h>
#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

/* Getter functions */
int64_t FFIAny_GetInt(const FFIAny* any) {
    if (any == NULL || any->type_id != FFI_TYPE_INT) {
        return 0;
    }
    return any->value.int_val;
}

double FFIAny_GetFloat(const FFIAny* any) {
    if (any == NULL || any->type_id != FFI_TYPE_FLOAT) {
        return 0.0;
    }
    return any->value.float_val;
}

const char* FFIAny_GetString(const FFIAny* any) {
    if (any == NULL || any->type_id != FFI_TYPE_STRING) {
        return NULL;
    }
    return any->value.str.data;
}

void* FFIAny_GetPointer(const FFIAny* any) {
    if (any == NULL) {
        return NULL;
    }
    if (any->type_id == FFI_TYPE_POINTER || 
        any->type_id == FFI_TYPE_OBJECT || 
        any->type_id == FFI_TYPE_FUNCTION) {
        return any->value.ptr;
    }
    return NULL;
}

int32_t FFIAny_GetType(const FFIAny* any) {
    if (any == NULL) {
        return FFI_TYPE_NONE;
    }
    return any->type_id;
}

/* Setter functions */
void FFIAny_SetNone(FFIAny* any) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    any->type_id = FFI_TYPE_NONE;
    any->value.ptr = NULL;
}

void FFIAny_SetInt(FFIAny* any, int64_t value) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    any->type_id = FFI_TYPE_INT;
    any->value.int_val = value;
}

void FFIAny_SetFloat(FFIAny* any, double value) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    any->type_id = FFI_TYPE_FLOAT;
    any->value.float_val = value;
}

void FFIAny_SetString(FFIAny* any, const char* value) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    if (value == NULL) {
        any->type_id = FFI_TYPE_NONE;
        any->value.str.data = NULL;
        any->value.str.size = 0;
        return;
    }
    any->type_id = FFI_TYPE_STRING;
    size_t len = strlen(value);
    any->value.str.data = FFI_String_Create(value);
    any->value.str.size = len;
}

void FFIAny_SetPointer(FFIAny* any, void* value) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    any->type_id = FFI_TYPE_POINTER;
    any->value.ptr = value;
}

void FFIAny_SetObject(FFIAny* any, void* object) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    any->type_id = FFI_TYPE_OBJECT;
    any->value.ptr = object;
}

void FFIAny_SetFunction(FFIAny* any, void* function) {
    if (any == NULL) {
        return;
    }
    FFIAny_Clear(any);
    any->type_id = FFI_TYPE_FUNCTION;
    any->value.ptr = function;
}

/* Utility functions */
void FFIAny_Clear(FFIAny* any) {
    if (any == NULL) {
        return;
    }
    /* Free string if it's owned */
    if (any->type_id == FFI_TYPE_STRING && any->value.str.data != NULL) {
        FFI_String_Free(any->value.str.data);
        any->value.str.data = NULL;
        any->value.str.size = 0;
    }
    /* Note: Objects are managed by reference counting, so we don't free them here */
    any->type_id = FFI_TYPE_NONE;
    any->value.ptr = NULL;
}
