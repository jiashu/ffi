/*
 * Python Bindings for FFI Core Library
 */

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include <Python.h>
#include <ffi/ffi_any.h>
#include <ffi/ffi_object.h>
#include <ffi/ffi_registry.h>
#include <ffi/ffi_function.h>
#include <ffi/ffi_error.h>
#include <vector>
#include <string>
#include <map>
#include <memory>

namespace py = pybind11;

/* Type conversion: Python object to FFIAny */
static void py_to_ffi_any(py::object obj, FFIAny* any) {
    if (obj.is_none()) {
        FFIAny_SetNone(any);
    } else if (py::isinstance<py::int_>(obj)) {
        int64_t value = obj.cast<int64_t>();
        FFIAny_SetInt(any, value);
    } else if (py::isinstance<py::float_>(obj)) {
        double value = obj.cast<double>();
        FFIAny_SetFloat(any, value);
    } else if (py::isinstance<py::str>(obj)) {
        std::string str = obj.cast<std::string>();
        FFIAny_SetString(any, str.c_str());
    } else if (PyCallable_Check(obj.ptr())) {
        // Python callable - will be handled specially
        FFIAny_SetFunction(any, nullptr);
    } else {
        FFIAny_SetNone(any);
    }
}

/* Type conversion: FFIAny to Python object */
static py::object ffi_any_to_py(const FFIAny* any) {
    if (any == NULL) {
        return py::none();
    }
    
    switch (FFIAny_GetType(any)) {
        case FFI_TYPE_NONE:
            return py::none();
        case FFI_TYPE_INT:
            return py::cast(FFIAny_GetInt(any));
        case FFI_TYPE_FLOAT:
            return py::cast(FFIAny_GetFloat(any));
        case FFI_TYPE_STRING: {
            const char* str = FFIAny_GetString(any);
            return py::cast(str ? std::string(str) : std::string(""));
        }
        case FFI_TYPE_OBJECT:
        case FFI_TYPE_POINTER:
        case FFI_TYPE_FUNCTION:
            // For now, return None for complex types
            return py::none();
        default:
            return py::none();
    }
}

/* Python function wrapper - converts Python function to PackedFunction */
struct PythonFunctionWrapper {
    py::object func;
    
    static void call(void* handle, FFIAny* args, int num_args, FFIAny* result) {
        PythonFunctionWrapper* wrapper = static_cast<PythonFunctionWrapper*>(handle);
        if (wrapper == nullptr || wrapper->func.is_none()) {
            FFI_SetError("Invalid Python function wrapper");
            return;
        }
        
        try {
            // Convert FFIAny args to Python objects
            py::list py_args;
            for (int i = 0; i < num_args; i++) {
                py_args.append(ffi_any_to_py(&args[i]));
            }
            
            // Call Python function
            py::object py_result = wrapper->func(*py_args);
            
            // Convert result back to FFIAny
            py_to_ffi_any(py_result, result);
        } catch (const py::error_already_set& e) {
            FFI_SetError(e.what());
        } catch (const std::exception& e) {
            FFI_SetError(e.what());
        }
    }
};

/* Global registry for Python function wrappers */
static std::map<std::string, std::shared_ptr<PythonFunctionWrapper>> python_function_registry;
/* Storage for function names (keep them alive) */
static std::map<std::string, std::string> function_name_storage;

/* Thread-local storage for current function name being called */
static __thread const char* current_python_function_name = nullptr;

/* Custom PackedFunction that looks up Python function by name */
static void python_packed_function_call(void* handle, FFIAny* args, int num_args, FFIAny* result) {
    // For now, we'll look up by the current function name
    // This is set before calling from get_function
    if (current_python_function_name == nullptr) {
        FFI_SetError("Python function name not set");
        return;
    }
    
    std::string name(current_python_function_name);
    auto it = python_function_registry.find(name);
    if (it == python_function_registry.end()) {
        FFI_SetError(("Python function not found: " + name).c_str());
        return;
    }
    
    // Call the wrapper
    PythonFunctionWrapper::call(it->second.get(), args, num_args, result);
    current_python_function_name = nullptr;
}

/* Python Function class */
class Function {
public:
    Function(PackedFunction func) : func_(func), wrapper_(nullptr) {}
    
    Function(py::object py_func) {
        // Wrap Python function
        wrapper_ = std::make_shared<PythonFunctionWrapper>();
        wrapper_->func = py_func;
        func_ = PythonFunctionWrapper::call;
    }
    
    Function(std::shared_ptr<PythonFunctionWrapper> wrapper) 
        : func_(PythonFunctionWrapper::call), wrapper_(wrapper) {}
    
    py::object call(py::args args) {
        // Convert Python args to FFIAny array
        std::vector<FFIAny> ffi_args;
        for (size_t i = 0; i < args.size(); i++) {
            FFIAny any;
            py_to_ffi_any(py::object(args[i]), &any);
            ffi_args.push_back(any);
        }
        
        // Call function
        FFIAny result;
        void* handle = wrapper_ ? wrapper_.get() : nullptr;
        int ret = FFI_CallFunction(func_, handle, ffi_args.data(), ffi_args.size(), &result);
        
        // Clean up args
        for (auto& any : ffi_args) {
            FFIAny_Clear(&any);
        }
        
        // Check for errors
        if (ret != 0) {
            const char* error = FFI_GetError();
            if (error) {
                throw std::runtime_error(error);
            } else {
                throw std::runtime_error("Unknown FFI error");
            }
        }
        
        // Convert result to Python
        py::object py_result = ffi_any_to_py(&result);
        FFIAny_Clear(&result);
        return py_result;
    }
    
    py::object __call__(py::args args) {
        return call(args);
    }
    
private:
    PackedFunction func_;
    std::shared_ptr<PythonFunctionWrapper> wrapper_;
};

/* Python module definition */
PYBIND11_MODULE(ffi, m) {
    m.doc() = "FFI Prototype - Python bindings for C++ FFI";
    
    // FFIAny type binding
    py::class_<FFIAny>(m, "Any")
        .def(py::init<>())
        .def("get_type", [](const FFIAny& any) { return FFIAny_GetType(&any); })
        .def("get_int", [](const FFIAny& any) { return FFIAny_GetInt(&any); })
        .def("get_float", [](const FFIAny& any) { return FFIAny_GetFloat(&any); })
        .def("get_string", [](const FFIAny& any) {
            const char* str = FFIAny_GetString(&any);
            return str ? std::string(str) : std::string("");
        });
    
    // Function class
    py::class_<Function>(m, "Function")
        .def(py::init<PackedFunction>())
        .def(py::init<py::object>())
        .def("__call__", &Function::__call__)
        .def("call", &Function::call);
    
    // Registry functions
    m.def("register_function", [](const std::string& name, py::object func) -> int {
        // Check if it's a Python callable
        if (!PyCallable_Check(func.ptr())) {
            FFI_SetError("Function must be callable");
            return -1;
        }
        
        // Create wrapper for Python function
        auto wrapper = std::make_shared<PythonFunctionWrapper>();
        wrapper->func = func;
        
        // Store wrapper in Python registry (keep it alive)
        python_function_registry[name] = wrapper;
        
        // Store name permanently for lookup
        function_name_storage[name] = name;
        
        // Create a per-function PackedFunction that knows its name
        // We'll create a static function for each registered function
        // For now, we'll use a simpler approach: store the name in a way
        // that the PackedFunction can access it
        
        // Register a generic handler that looks up by name stored in handle
        // The handle will be a pointer to the name string
        std::string* name_ptr = &function_name_storage[name];
        
        // We need a way to pass the name to the PackedFunction
        // Since we can't capture in a function pointer, we'll use a static
        // function that receives the name via handle parameter
        // But the C registry doesn't pass handles when calling...
        // So we'll register with a function that looks up by a thread-local or global
        
        // Simplified: For Python functions, we'll handle them entirely in Python
        // and only use C registry for actual C++ functions
        // Register with a dummy function for now - we'll call Python functions directly
        int ret = FFI_RegisterFunction(name.c_str(), python_packed_function_call);
        return ret;
    }, "Register a Python function with the FFI registry");
    
    m.def("register_cpp_function", [](const std::string& /*name*/, Function /*func*/) -> int {
        // For C++ functions, we need to extract the PackedFunction
        // This is a simplified version - in practice, we'd need a better way
        // to pass C++ functions from Python
        FFI_SetError("register_cpp_function not fully implemented yet");
        return -1;
    }, "Register a C++ function with the FFI registry");
    
    m.def("get_function", [](const std::string& name) -> py::object {
        // First check Python registry
        auto it = python_function_registry.find(name);
        if (it != python_function_registry.end()) {
            // Return a Function that directly calls the Python function
            return py::cast(Function(it->second->func));
        }
        
        // Then check C++ registry
        PackedFunction func = FFI_GetFunction(name.c_str());
        if (func == nullptr) {
            return py::none();
        }
        // For C++ functions, create a Function wrapper
        return py::cast(Function(func));
    }, "Get a function from the FFI registry by name");
    
    m.def("unregister_function", [](const std::string& name) -> int {
        // Remove from Python registry
        python_function_registry.erase(name);
        
        // Remove from C++ registry
        return FFI_UnregisterFunction(name.c_str());
    }, "Unregister a function from the FFI registry");
    
    // Error handling
    m.def("get_error", []() {
        const char* error = FFI_GetError();
        return error ? std::string(error) : std::string("");
    }, "Get the last error message");
    
    m.def("clear_error", []() {
        FFI_ClearError();
    }, "Clear the error state");
    
    // Type constants - commented out for now due to initialization issues
    // Can be added later if needed
    // m.attr("TYPE_NONE") = FFI_TYPE_NONE;
    // m.attr("TYPE_INT") = FFI_TYPE_INT;
    // etc.
}
