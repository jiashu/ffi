"""
Simple tests for Function registration and calling
"""

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../build/python'))

import ffi

def test_single_function():
    """Test registering and calling a single function"""
    def add(a, b):
        return a + b
    
    result = ffi.register_function("add", add)
    assert result == 0
    
    func = ffi.get_function("add")
    assert func is not None
    
    result = func(10, 20)
    assert result == 30
    print("Single function test passed!")

if __name__ == "__main__":
    test_single_function()
    print("All simple tests passed!")
