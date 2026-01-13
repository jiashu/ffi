/*
 * Inlining Pass (C++)
 * Inlines function calls
 */

#include <ffi/compiler/ir_nodes.h>
#include <ffi/compiler/ir_module.h>
#include <ffi/compiler/pass.h>
#include <ffi/ffi_error.h>
#include <string.h>

/* Helper: Clone a node (simplified - just returns the same node for now) */
static IRNode* clone_node(IRNode* node) {
    if (node == NULL) {
        return NULL;
    }
    
    // Increment reference count (simplified cloning)
    // In a real implementation, we'd do a deep copy
    FFIObject_IncRef((FFIObject*)node);
    return node;
}

/* Helper: Inline a function call */
static IRNode* inline_call(CallNode* call, FunctionNode* func, IRModule* module) {
    if (call == NULL || func == NULL) {
        return NULL;
    }
    
    // Check if argument count matches parameter count
    if (call->num_args != func->num_params) {
        return NULL;  // Can't inline - argument mismatch
    }
    
    // For now, this is a simplified inlining
    // In a real implementation, we would:
    // 1. Clone the function body
    // 2. Substitute parameters with arguments
    // 3. Replace the call with the inlined body
    
    // Simplified: just return the function body
    // (This doesn't do parameter substitution, but demonstrates the concept)
    if (func->body != NULL) {
        return clone_node(func->body);
    }
    
    return NULL;
}

/* Helper: Recursively inline calls in a node */
static IRNode* inline_node(IRNode* node, IRModule* module) {
    if (node == NULL || module == NULL) {
        return NULL;
    }
    
    IRNodeType type = IRNode_GetType(node);
    
    switch (type) {
        case IR_NODE_CONSTANT:
        case IR_NODE_VARIABLE:
            return node;  // No inlining needed
            
        case IR_NODE_CALL: {
            CallNode* call = (CallNode*)node;
            
            // First, inline all arguments
            for (int i = 0; i < call->num_args; i++) {
                IRNode* inlined_arg = inline_node(call->args[i], module);
                if (inlined_arg != call->args[i]) {
                    FFIObject_DecRef((FFIObject*)call->args[i]);
                    call->args[i] = inlined_arg;
                }
            }
            
            // Try to inline this call
            if (call->func_name != NULL) {
                FunctionNode* func = IRModule_GetFunction(module, call->func_name);
                if (func != NULL) {
                    IRNode* inlined = inline_call(call, func, module);
                    if (inlined != NULL) {
                        // Call was inlined
                        return inlined;
                    }
                }
            }
            
            return node;  // Couldn't inline
        }
        
        case IR_NODE_FUNCTION: {
            FunctionNode* func = (FunctionNode*)node;
            
            // Inline the function body
            if (func->body != NULL) {
                IRNode* inlined_body = inline_node(func->body, module);
                if (inlined_body != func->body) {
                    FunctionNode_SetBody(func, inlined_body);
                }
            }
            
            return node;
        }
        
        default:
            return node;
    }
}

/* Inlining pass function */
IRModule* inlining_pass(IRModule* module, void* context) {
    (void)context;  // Unused
    
    if (module == NULL) {
        FFI_SetError("Module is NULL");
        return NULL;
    }
    
    // Inline calls in all functions
    for (int i = 0; i < module->num_functions; i++) {
        if (module->functions[i] != NULL) {
            inline_node((IRNode*)module->functions[i], module);
        }
    }
    
    return module;
}

/* Register the pass as an FFI function */
extern "C" {
    void inlining_pass_ffi(void* handle, FFIAny* args, int num_args, FFIAny* result) {
        (void)handle;
        
        if (num_args != 1) {
            FFI_SetError("inlining_pass expects 1 argument (IRModule)");
            return;
        }
        
        IRModule* module = (IRModule*)FFIAny_GetPointer(&args[0]);
        if (module == NULL) {
            FFI_SetError("Invalid module argument");
            return;
        }
        
        IRModule* result_module = inlining_pass(module, NULL);
        FFIAny_SetPointer(result, result_module);
    }
}
