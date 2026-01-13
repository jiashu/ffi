/*
 * FFIObject - Base structure for heap-allocated objects with reference counting
 */

#ifndef FFI_OBJECT_H
#define FFI_OBJECT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Forward declaration */
typedef struct FFIObject FFIObject;

/* Object type identifier */
typedef int32_t FFIObjectType;

/* Deleter function type */
typedef void (*FFIObjectDeleter)(FFIObject* obj);

/* 
 * FFIObject - Base structure for all heap-allocated objects
 * All objects must start with this header
 */
struct FFIObject {
    int32_t ref_count;          /* Reference count */
    FFIObjectType type_id;      /* Object type identifier */
    FFIObjectDeleter deleter;   /* Destructor function */
    /* Object-specific data follows */
};

/* Object management functions */
FFIObject* FFIObject_Create(FFIObjectType type_id, FFIObjectDeleter deleter, size_t size);
void FFIObject_IncRef(FFIObject* obj);
void FFIObject_DecRef(FFIObject* obj);
int32_t FFIObject_GetRefCount(const FFIObject* obj);
FFIObjectType FFIObject_GetType(const FFIObject* obj);

#ifdef __cplusplus
}
#endif

#endif /* FFI_OBJECT_H */
