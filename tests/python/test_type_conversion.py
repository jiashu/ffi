"""
Tests for type conversion between Python and FFIAny
"""

import sys
import os

# Add build directory to path
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../build/python'))

import ffi

def test_int_conversion():
    """Test int conversion"""
    # Create FFIAny from Python int
    any_val = ffi.Any()
    any_val.set_int(42)
    assert any_val.get_type() == ffi.TYPE_INT
    assert any_val.get_int() == 42
    
    # Test large int
    any_val.set_int(2**50)
    assert any_val.get_int() == 2**50

def test_float_conversion():
    """Test float conversion"""
    any_val = ffi.Any()
    any_val.set_float(3.14)
    assert any_val.get_type() == ffi.TYPE_FLOAT
    assert abs(any_val.get_float() - 3.14) < 1e-10

def test_string_conversion():
    """Test string conversion"""
    any_val = ffi.Any()
    any_val.set_string("hello")
    assert any_val.get_type() == ffi.TYPE_STRING
    assert any_val.get_string() == "hello"
    
    # Test unicode
    any_val.set_string("世界")
    assert any_val.get_string() == "世界"

def test_none_conversion():
    """Test None conversion"""
    any_val = ffi.Any()
    any_val.set_none()
    assert any_val.get_type() == ffi.TYPE_NONE

if __name__ == "__main__":
    test_int_conversion()
    test_float_conversion()
    test_string_conversion()
    test_none_conversion()
    print("All type conversion tests passed!")
