/*
 * C++ Smart Pointer wrapper for FFIObject
 */

#ifndef FFI_OBJECT_REF_HPP
#define FFI_OBJECT_REF_HPP

#include <ffi/ffi_object.h>
#include <ffi/exception.hpp>
#include <cassert>

namespace ffi {

template<typename T = FFIObject>
class ObjectRef {
public:
    // Default constructor (null reference)
    ObjectRef() : obj_(nullptr) {}
    
    // Constructor from raw pointer (takes ownership)
    explicit ObjectRef(T* obj) : obj_(obj) {
        // Object should already have ref_count = 1
    }
    
    // Copy constructor (increments reference count)
    ObjectRef(const ObjectRef& other) : obj_(other.obj_) {
        if (obj_) {
            FFIObject_IncRef(obj_);
        }
    }
    
    // Move constructor
    ObjectRef(ObjectRef&& other) noexcept : obj_(other.obj_) {
        other.obj_ = nullptr;
    }
    
    // Destructor (decrements reference count)
    ~ObjectRef() {
        if (obj_) {
            FFIObject_DecRef(obj_);
        }
    }
    
    // Copy assignment
    ObjectRef& operator=(const ObjectRef& other) {
        if (this != &other) {
            if (obj_) {
                FFIObject_DecRef(obj_);
            }
            obj_ = other.obj_;
            if (obj_) {
                FFIObject_IncRef(obj_);
            }
        }
        return *this;
    }
    
    // Move assignment
    ObjectRef& operator=(ObjectRef&& other) noexcept {
        if (this != &other) {
            if (obj_) {
                FFIObject_DecRef(obj_);
            }
            obj_ = other.obj_;
            other.obj_ = nullptr;
        }
        return *this;
    }
    
    // Dereference operators
    T* get() const {
        return obj_;
    }
    
    T* operator->() const {
        assert(obj_ != nullptr);
        return obj_;
    }
    
    T& operator*() const {
        assert(obj_ != nullptr);
        return *obj_;
    }
    
    // Boolean conversion (check if not null)
    explicit operator bool() const {
        return obj_ != nullptr;
    }
    
    // Check if null
    bool is_null() const {
        return obj_ == nullptr;
    }
    
    // Get reference count
    int32_t ref_count() const {
        if (obj_) {
            return FFIObject_GetRefCount(obj_);
        }
        return 0;
    }
    
    // Get object type
    int32_t type() const {
        if (obj_) {
            return FFIObject_GetType(obj_);
        }
        return 0;
    }
    
    // Release ownership (returns raw pointer, caller responsible for DecRef)
    T* release() {
        T* tmp = obj_;
        obj_ = nullptr;
        return tmp;
    }
    
    // Reset to null
    void reset() {
        if (obj_) {
            FFIObject_DecRef(obj_);
            obj_ = nullptr;
        }
    }
    
    // Reset to new object
    void reset(T* obj) {
        if (obj_) {
            FFIObject_DecRef(obj_);
        }
        obj_ = obj;
    }

private:
    T* obj_;
};

} // namespace ffi

#endif // FFI_OBJECT_REF_HPP
