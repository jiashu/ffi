/*
 * FFIObject Implementation
 */

#include <ffi/ffi_object.h>
#include <stdlib.h>
#include <string.h>

FFIObject* FFIObject_Create(FFIObjectType type_id, FFIObjectDeleter deleter, size_t size) {
    if (size < sizeof(FFIObject)) {
        return NULL;
    }
    
    FFIObject* obj = (FFIObject*)malloc(size);
    if (obj == NULL) {
        return NULL;
    }
    
    /* Initialize object header */
    obj->ref_count = 1;
    obj->type_id = type_id;
    obj->deleter = deleter;
    
    /* Zero out the rest of the object */
    if (size > sizeof(FFIObject)) {
        memset((char*)obj + sizeof(FFIObject), 0, size - sizeof(FFIObject));
    }
    
    return obj;
}

void FFIObject_IncRef(FFIObject* obj) {
    if (obj == NULL) {
        return;
    }
    obj->ref_count++;
}

void FFIObject_DecRef(FFIObject* obj) {
    if (obj == NULL) {
        return;
    }
    
    obj->ref_count--;
    
    if (obj->ref_count <= 0) {
        /* Call deleter if provided */
        if (obj->deleter != NULL) {
            obj->deleter(obj);
        }
        /* Free the object */
        free(obj);
    }
}

int32_t FFIObject_GetRefCount(const FFIObject* obj) {
    if (obj == NULL) {
        return 0;
    }
    return obj->ref_count;
}

FFIObjectType FFIObject_GetType(const FFIObject* obj) {
    if (obj == NULL) {
        return 0;
    }
    return obj->type_id;
}
