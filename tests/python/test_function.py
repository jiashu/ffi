"""
Tests for Function registration and calling
"""

import sys
import os

# Add build directory to path
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../build/python'))

import ffi

def test_register_python_function():
    """Test registering a Python function"""
    def add(a, b):
        return a + b
    
    result = ffi.register_function("test_add", add)
    assert result == 0
    
    # Get function back
    func = ffi.get_function("test_add")
    assert func is not None
    
    # Call function
    result = func(10, 20)
    assert result == 30

def test_register_multiply():
    """Test another function"""
    def multiply(x, y):
        return x * y
    
    ffi.register_function("multiply", multiply)
    func = ffi.get_function("multiply")
    assert func(6, 7) == 42

def test_function_with_strings():
    """Test function with string arguments"""
    def concat(a, b):
        return a + b
    
    ffi.register_function("concat", concat)
    func = ffi.get_function("concat")
    result = func("Hello, ", "World!")
    assert result == "Hello, World!"

def test_unregister_function():
    """Test unregistering a function"""
    def test_func():
        return 42
    
    ffi.register_function("test_func", test_func)
    func = ffi.get_function("test_func")
    assert func() == 42
    
    # Unregister
    result = ffi.unregister_function("test_func")
    assert result == 0
    
    # Should not be found
    func = ffi.get_function("test_func")
    assert func is None

if __name__ == "__main__":
    test_register_python_function()
    test_register_multiply()
    test_function_with_strings()
    test_unregister_function()
    print("All function tests passed!")
