/*
 * Tests for FFIObject
 */

#include <ffi/ffi_object.h>
#include <assert.h>

static int destructor_called = 0;

static void test_deleter(FFIObject* obj) {
    destructor_called = 1;
}

static void test_ffi_object_create(void) {
    FFIObject* obj = FFIObject_Create(1, test_deleter, sizeof(FFIObject));
    assert(obj != NULL);
    assert(FFIObject_GetRefCount(obj) == 1);
    assert(FFIObject_GetType(obj) == 1);
    
    FFIObject_DecRef(obj);
}

static void test_ffi_object_ref_counting(void) {
    FFIObject* obj = FFIObject_Create(1, test_deleter, sizeof(FFIObject));
    assert(obj != NULL);
    assert(FFIObject_GetRefCount(obj) == 1);
    
    FFIObject_IncRef(obj);
    assert(FFIObject_GetRefCount(obj) == 2);
    
    FFIObject_IncRef(obj);
    assert(FFIObject_GetRefCount(obj) == 3);
    
    FFIObject_DecRef(obj);
    assert(FFIObject_GetRefCount(obj) == 2);
    
    FFIObject_DecRef(obj);
    assert(FFIObject_GetRefCount(obj) == 1);
    
    destructor_called = 0;
    FFIObject_DecRef(obj);
    assert(destructor_called == 1);
}

static void test_ffi_object_null(void) {
    FFIObject_IncRef(NULL);
    FFIObject_DecRef(NULL);
    assert(FFIObject_GetRefCount(NULL) == 0);
    assert(FFIObject_GetType(NULL) == 0);
}

int main(void) {
    test_ffi_object_create();
    test_ffi_object_ref_counting();
    test_ffi_object_null();
    return 0;
}
