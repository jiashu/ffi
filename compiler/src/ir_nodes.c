/*
 * Basic IR Node Types Implementation
 */

#include <ffi/compiler/ir_nodes.h>
#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

/* VariableNode */
VariableNode* VariableNode_Create(const char* name, int32_t type) {
    // Allocate VariableNode directly (it extends IRNode)
    VariableNode* node = (VariableNode*)FFIObject_Create(
        (FFIObjectType)IR_NODE_VARIABLE,
        NULL,  // Will set deleter later if needed
        sizeof(VariableNode)
    );
    if (node == NULL) {
        return NULL;
    }
    
    // Initialize base IRNode fields
    node->base.node_type = IR_NODE_VARIABLE;
    node->base.name = name ? FFI_String_Create(name) : NULL;
    
    // Initialize VariableNode-specific fields
    node->var_name = name ? FFI_String_Create(name) : NULL;
    node->var_type = type;
    
    return node;
}

void VariableNode_Destroy(VariableNode* node) {
    if (node) {
        if (node->var_name) {
            FFI_String_Free(node->var_name);
        }
        IRNode_Destroy((IRNode*)node);
    }
}

/* ConstantNode */
ConstantNode* ConstantNode_Create(const FFIAny* value) {
    ConstantNode* node = (ConstantNode*)FFIObject_Create(
        (FFIObjectType)IR_NODE_CONSTANT,
        NULL,
        sizeof(ConstantNode)
    );
    if (node == NULL) {
        return NULL;
    }
    
    // Initialize base IRNode fields
    node->base.node_type = IR_NODE_CONSTANT;
    node->base.name = NULL;
    
    // Copy the value
    node->value.type_id = value->type_id;
    node->value.value = value->value;
    // For strings, we need to copy the string data
    if (value->type_id == FFI_TYPE_STRING && value->value.str.data) {
        node->value.value.str.data = FFI_String_Create(value->value.str.data);
        node->value.value.str.size = value->value.str.size;
    } else {
        node->value.value.str.data = NULL;
        node->value.value.str.size = 0;
    }
    
    return node;
}

void ConstantNode_Destroy(ConstantNode* node) {
    if (node) {
        FFIAny_Clear(&node->value);
        IRNode_Destroy((IRNode*)node);
    }
}

/* CallNode */
CallNode* CallNode_Create(const char* func_name, int32_t return_type) {
    CallNode* node = (CallNode*)FFIObject_Create(
        (FFIObjectType)IR_NODE_CALL,
        NULL,
        sizeof(CallNode)
    );
    if (node == NULL) {
        return NULL;
    }
    
    // Initialize base IRNode fields
    node->base.node_type = IR_NODE_CALL;
    node->base.name = NULL;
    
    // Initialize CallNode-specific fields
    node->func_name = func_name ? FFI_String_Create(func_name) : NULL;
    node->args = NULL;
    node->num_args = 0;
    node->return_type = return_type;
    
    return node;
}

void CallNode_AddArg(CallNode* node, IRNode* arg) {
    if (node == NULL || arg == NULL) {
        return;
    }
    
    // Increment reference count for the argument
    FFIObject_IncRef((FFIObject*)arg);
    
    // Reallocate args array
    node->args = (IRNode**)realloc(node->args, sizeof(IRNode*) * (node->num_args + 1));
    node->args[node->num_args] = arg;
    node->num_args++;
}

void CallNode_Destroy(CallNode* node) {
    if (node) {
        if (node->func_name) {
            FFI_String_Free(node->func_name);
        }
        // Decrement reference count for all arguments
        for (int i = 0; i < node->num_args; i++) {
            if (node->args[i]) {
                FFIObject_DecRef((FFIObject*)node->args[i]);
            }
        }
        if (node->args) {
            free(node->args);
        }
        IRNode_Destroy((IRNode*)node);
    }
}

/* FunctionNode */
FunctionNode* FunctionNode_Create(const char* name, int32_t return_type) {
    FunctionNode* node = (FunctionNode*)FFIObject_Create(
        (FFIObjectType)IR_NODE_FUNCTION,
        NULL,
        sizeof(FunctionNode)
    );
    if (node == NULL) {
        return NULL;
    }
    
    // Initialize base IRNode fields
    node->base.node_type = IR_NODE_FUNCTION;
    node->base.name = name ? FFI_String_Create(name) : NULL;
    
    // Initialize FunctionNode-specific fields
    node->func_name = name ? FFI_String_Create(name) : NULL;
    node->params = NULL;
    node->num_params = 0;
    node->body = NULL;
    node->return_type = return_type;
    
    return node;
}

void FunctionNode_AddParam(FunctionNode* node, VariableNode* param) {
    if (node == NULL || param == NULL) {
        return;
    }
    
    // Increment reference count
    FFIObject_IncRef((FFIObject*)param);
    
    // Reallocate params array
    node->params = (VariableNode**)realloc(node->params, sizeof(VariableNode*) * (node->num_params + 1));
    node->params[node->num_params] = param;
    node->num_params++;
}

void FunctionNode_SetBody(FunctionNode* node, IRNode* body) {
    if (node == NULL) {
        return;
    }
    
    // Decrement old body if exists
    if (node->body) {
        FFIObject_DecRef((FFIObject*)node->body);
    }
    
    // Set new body and increment reference
    node->body = body;
    if (body) {
        FFIObject_IncRef((FFIObject*)body);
    }
}

void FunctionNode_Destroy(FunctionNode* node) {
    if (node) {
        if (node->func_name) {
            FFI_String_Free(node->func_name);
        }
        // Decrement reference count for all parameters
        for (int i = 0; i < node->num_params; i++) {
            if (node->params[i]) {
                FFIObject_DecRef((FFIObject*)node->params[i]);
            }
        }
        if (node->params) {
            free(node->params);
        }
        if (node->body) {
            FFIObject_DecRef((FFIObject*)node->body);
        }
        IRNode_Destroy((IRNode*)node);
    }
}
