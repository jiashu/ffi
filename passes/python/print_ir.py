"""
Print IR Pass (Python)
Pretty prints the IR module
"""

import sys
import os

# Add build directory to path  
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../../build/python'))

def print_ir_pass(module, context=None):
    """
    Print IR pass - pretty prints the IR module.
    
    Args:
        module: IRModule to print
        context: Optional pass context
        
    Returns:
        The same module (pass doesn't modify IR)
    """
    # This is a placeholder that demonstrates the concept
    # In a full implementation, we'd use the IRModule_ToString function
    # from the compiler library
    
    print("=" * 60)
    print("IR Module:")
    print("=" * 60)
    
    # For now, just print a message
    # In a real implementation, we'd call IRModule_ToString
    print("  (IR printing would go here)")
    print("  Module would be serialized and printed")
    
    print("=" * 60)
    
    return module

def register_print_ir():
    """Register the print IR pass with FFI"""
    try:
        import ffi
        ffi.register_function("print_ir", print_ir_pass)
        print("Print IR pass registered")
    except Exception as e:
        print(f"Failed to register print IR pass: {e}")

if __name__ == "__main__":
    register_print_ir()
