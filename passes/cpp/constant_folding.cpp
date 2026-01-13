/*
 * Constant Folding Pass (C++)
 * Folds constant expressions in the IR
 */

#include <ffi/compiler/ir_nodes.h>
#include <ffi/compiler/ir_module.h>
#include <ffi/compiler/pass.h>
#include <ffi/ffi_any.h>
#include <ffi/ffi_error.h>
#include <string.h>
#include <stdlib.h>

/* Helper: Check if a node is a constant */
static bool is_constant(IRNode* node) {
    if (node == NULL) {
        return false;
    }
    return IRNode_GetType(node) == IR_NODE_CONSTANT;
}

/* Helper: Get constant value from a ConstantNode */
static bool get_constant_value(ConstantNode* cnst, int64_t* int_val) {
    if (cnst == NULL || cnst->value.type_id != FFI_TYPE_INT) {
        return false;
    }
    *int_val = FFIAny_GetInt(&cnst->value);
    return true;
}

/* Helper: Create a constant node */
static ConstantNode* create_constant_int(int64_t value) {
    FFIAny any;
    FFIAny_SetInt(&any, value);
    ConstantNode* cnst = ConstantNode_Create(&any);
    FFIAny_Clear(&any);
    return cnst;
}

/* Helper: Fold a call node if possible */
static IRNode* fold_call(CallNode* call) {
    if (call == NULL) {
        return NULL;
    }
    
    // Only fold if all arguments are constants
    for (int i = 0; i < call->num_args; i++) {
        if (!is_constant(call->args[i])) {
            return NULL;  // Can't fold
        }
    }
    
    // For now, only handle simple arithmetic operations
    // In a real compiler, we'd have a more sophisticated evaluation system
    if (call->num_args == 2 && call->func_name != NULL) {
        int64_t val1, val2;
        ConstantNode* arg1 = (ConstantNode*)call->args[0];
        ConstantNode* arg2 = (ConstantNode*)call->args[1];
        
        if (!get_constant_value(arg1, &val1) || !get_constant_value(arg2, &val2)) {
            return NULL;
        }
        
        int64_t result = 0;
        if (strcmp(call->func_name, "add") == 0) {
            result = val1 + val2;
        } else if (strcmp(call->func_name, "multiply") == 0) {
            result = val1 * val2;
        } else if (strcmp(call->func_name, "subtract") == 0) {
            result = val1 - val2;
        } else {
            return NULL;  // Unknown operation
        }
        
        // Create new constant node with result
        return (IRNode*)create_constant_int(result);
    }
    
    return NULL;
}

/* Helper: Recursively fold constants in a node */
static IRNode* fold_node(IRNode* node) {
    if (node == NULL) {
        return NULL;
    }
    
    IRNodeType type = IRNode_GetType(node);
    
    switch (type) {
        case IR_NODE_CONSTANT:
        case IR_NODE_VARIABLE:
            // These are already folded (or can't be folded)
            return node;
            
        case IR_NODE_CALL: {
            CallNode* call = (CallNode*)node;
            
            // First, fold all arguments
            for (int i = 0; i < call->num_args; i++) {
                IRNode* folded_arg = fold_node(call->args[i]);
                if (folded_arg != call->args[i]) {
                    // Argument was folded, replace it
                    FFIObject_DecRef((FFIObject*)call->args[i]);
                    call->args[i] = folded_arg;
                    // folded_arg already has correct ref count
                }
            }
            
            // Try to fold the call itself
            IRNode* folded = fold_call(call);
            if (folded != NULL) {
                // Call was folded to a constant
                // Decrement ref count of call (caller will handle cleanup)
                return folded;
            }
            
            return node;  // Couldn't fold
        }
        
        case IR_NODE_FUNCTION: {
            FunctionNode* func = (FunctionNode*)node;
            
            // Fold the function body
            if (func->body != NULL) {
                IRNode* folded_body = fold_node(func->body);
                if (folded_body != func->body) {
                    FunctionNode_SetBody(func, folded_body);
                }
            }
            
            return node;
        }
        
        default:
            return node;
    }
}

/* Constant folding pass function */
IRModule* constant_folding_pass(IRModule* module, void* context) {
    (void)context;  // Unused
    
    if (module == NULL) {
        FFI_SetError("Module is NULL");
        return NULL;
    }
    
    // Create a new module (or modify in place - for simplicity, we'll modify in place)
    // In a real compiler, we'd probably create a new module
    
    // Fold constants in all functions
    for (int i = 0; i < module->num_functions; i++) {
        if (module->functions[i] != NULL) {
            fold_node((IRNode*)module->functions[i]);
        }
    }
    
    return module;
}

/* Register the pass as an FFI function */
extern "C" {
    void constant_folding_pass_ffi(void* handle, FFIAny* args, int num_args, FFIAny* result) {
        (void)handle;
        
        if (num_args != 1) {
            FFI_SetError("constant_folding_pass expects 1 argument (IRModule)");
            return;
        }
        
        // Get module from args
        // For now, we'll use a simplified approach - in a real implementation,
        // we'd need proper type conversion
        IRModule* module = (IRModule*)FFIAny_GetPointer(&args[0]);
        if (module == NULL) {
            FFI_SetError("Invalid module argument");
            return;
        }
        
        // Run the pass
        IRModule* result_module = constant_folding_pass(module, NULL);
        
        // Set result
        FFIAny_SetPointer(result, result_module);
    }
}
