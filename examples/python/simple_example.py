"""
Simple example demonstrating FFI Python bindings
"""

import sys
import os

# Add build directory to path
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../build/python'))

import ffi

def main():
    print("FFI Prototype - Python Example")
    print("=" * 40)
    print()
    
    # Register a Python function
    print("Registering Python functions...")
    
    def add(a, b):
        """Add two numbers"""
        return a + b
    
    def multiply(x, y):
        """Multiply two numbers"""
        return x * y
    
    def greet(name):
        """Greet someone"""
        return f"Hello, {name}!"
    
    ffi.register_function("add", add)
    ffi.register_function("multiply", multiply)
    ffi.register_function("greet", greet)
    print("Functions registered.")
    print()
    
    # Get and call functions
    print("Testing add function:")
    add_func = ffi.get_function("add")
    result = add_func(15, 27)
    print(f"  15 + 27 = {result}")
    print()
    
    print("Testing multiply function:")
    mult_func = ffi.get_function("multiply")
    result = mult_func(6, 7)
    print(f"  6 * 7 = {result}")
    print()
    
    print("Testing greet function:")
    greet_func = ffi.get_function("greet")
    result = greet_func("World")
    print(f"  greet('World') = {result}")
    print()
    
    # Test chaining
    print("Testing function chaining:")
    result1 = add_func(10, 20)
    result2 = mult_func(result1, 2)
    print(f"  (10 + 20) * 2 = {result2}")
    print()
    
    print("Example completed successfully!")

if __name__ == "__main__":
    main()
