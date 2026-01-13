"""Minimal test to isolate issues"""

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../build/python'))

try:
    print("Importing ffi module...")
    import ffi
    print("Module imported successfully!")
    
    print("Testing register_function...")
    def test_func(x):
        return x * 2
    
    result = ffi.register_function("test", test_func)
    print(f"Registration result: {result}")
    
    print("Testing get_function...")
    func = ffi.get_function("test")
    print(f"Got function: {func}")
    
    if func is not None:
        print("Calling function...")
        result = func(5)
        print(f"Result: {result}")
    
    print("Test completed!")
except Exception as e:
    import traceback
    print(f"Error: {e}")
    traceback.print_exc()
