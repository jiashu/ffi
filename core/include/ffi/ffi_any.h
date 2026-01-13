/*
 * FFIAny - Tagged union for type-erased values
 * 
 * This structure can represent various data types in a type-erased way,
 * enabling seamless data passing across language boundaries.
 */

#ifndef FFI_ANY_H
#define FFI_ANY_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Type identifiers for FFIAny */
typedef enum {
    FFI_TYPE_NONE = 0,      /* Null/none value */
    FFI_TYPE_INT = 1,       /* Integer value (int64_t) */
    FFI_TYPE_FLOAT = 2,     /* Floating point value (double) */
    FFI_TYPE_STRING = 3,    /* String value (owned pointer) */
    FFI_TYPE_OBJECT = 4,    /* Object reference (FFIObject*) */
    FFI_TYPE_FUNCTION = 5,  /* Function reference */
    FFI_TYPE_POINTER = 6   /* Opaque pointer */
} FFIType;

/* 
 * FFIAny - 16-byte tagged union structure
 * Layout: type_id (4 bytes) + union (8 bytes) + padding (4 bytes)
 */
typedef struct {
    int32_t type_id;        /* Type identifier */
    union {
        int64_t int_val;    /* For FFI_TYPE_INT */
        double float_val;   /* For FFI_TYPE_FLOAT */
        void* ptr;          /* For FFI_TYPE_OBJECT, FFI_TYPE_FUNCTION, FFI_TYPE_POINTER */
        struct {
            char* data;     /* String data (owned) */
            size_t size;    /* String length */
        } str;             /* For FFI_TYPE_STRING */
    } value;
} FFIAny;

/* Getter functions */
int64_t FFIAny_GetInt(const FFIAny* any);
double FFIAny_GetFloat(const FFIAny* any);
const char* FFIAny_GetString(const FFIAny* any);
void* FFIAny_GetPointer(const FFIAny* any);
int32_t FFIAny_GetType(const FFIAny* any);

/* Setter functions */
void FFIAny_SetNone(FFIAny* any);
void FFIAny_SetInt(FFIAny* any, int64_t value);
void FFIAny_SetFloat(FFIAny* any, double value);
void FFIAny_SetString(FFIAny* any, const char* value);
void FFIAny_SetPointer(FFIAny* any, void* value);
void FFIAny_SetObject(FFIAny* any, void* object);
void FFIAny_SetFunction(FFIAny* any, void* function);

/* Utility functions */
void FFIAny_Clear(FFIAny* any);  /* Clear and free any owned resources */

#ifdef __cplusplus
}
#endif

#endif /* FFI_ANY_H */
