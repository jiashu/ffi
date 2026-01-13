/*
 * IR Serialization Implementation
 */

#include <ffi/compiler/ir_serialize.h>
#include <ffi/compiler/ir_nodes.h>
#include <ffi/ffi_any.h>
#include <ffi/ffi_memory.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Helper to get string representation of a node */
static char* node_to_string(IRNode* node, int indent) {
    if (node == NULL) {
        return FFI_String_Create("null");
    }
    
    char indent_str[256];
    for (int i = 0; i < indent && i < 255; i++) {
        indent_str[i] = ' ';
    }
    indent_str[indent < 255 ? indent : 255] = '\0';
    
    char buffer[1024];
    buffer[0] = '\0';
    
    switch (IRNode_GetType(node)) {
        case IR_NODE_VARIABLE: {
            VariableNode* var = (VariableNode*)node;
            snprintf(buffer, sizeof(buffer), "%sVariable(%s)", indent_str, 
                    var->var_name ? var->var_name : "unnamed");
            break;
        }
        case IR_NODE_CONSTANT: {
            ConstantNode* cnst = (ConstantNode*)node;
            const FFIAny* val = &cnst->value;
            if (val->type_id == FFI_TYPE_INT) {
                snprintf(buffer, sizeof(buffer), "%sConstant(%lld)", indent_str, 
                        (long long)FFIAny_GetInt(val));
            } else if (val->type_id == FFI_TYPE_FLOAT) {
                snprintf(buffer, sizeof(buffer), "%sConstant(%f)", indent_str, 
                        FFIAny_GetFloat(val));
            } else if (val->type_id == FFI_TYPE_STRING) {
                const char* str = FFIAny_GetString(val);
                snprintf(buffer, sizeof(buffer), "%sConstant(\"%s\")", indent_str, 
                        str ? str : "");
            } else {
                snprintf(buffer, sizeof(buffer), "%sConstant(?)", indent_str);
            }
            break;
        }
        case IR_NODE_CALL: {
            CallNode* call = (CallNode*)node;
            snprintf(buffer, sizeof(buffer), "%sCall(%s", indent_str, 
                    call->func_name ? call->func_name : "unknown");
            // Add arguments
            for (int i = 0; i < call->num_args; i++) {
                char* arg_str = node_to_string(call->args[i], 0);
                strcat(buffer, ", ");
                strcat(buffer, arg_str);
                FFI_String_Free(arg_str);
            }
            strcat(buffer, ")");
            break;
        }
        case IR_NODE_FUNCTION: {
            FunctionNode* func = (FunctionNode*)node;
            snprintf(buffer, sizeof(buffer), "%sFunction %s(", indent_str, 
                    func->func_name ? func->func_name : "unnamed");
            // Add parameters
            for (int i = 0; i < func->num_params; i++) {
                if (i > 0) strcat(buffer, ", ");
                if (func->params[i] && func->params[i]->var_name) {
                    strcat(buffer, func->params[i]->var_name);
                }
            }
            strcat(buffer, ") {\n");
            if (func->body) {
                char* body_str = node_to_string(func->body, indent + 2);
                strcat(buffer, body_str);
                FFI_String_Free(body_str);
            }
            strcat(buffer, "\n");
            strcat(buffer, indent_str);
            strcat(buffer, "}");
            break;
        }
        default:
            snprintf(buffer, sizeof(buffer), "%sUnknownNode", indent_str);
            break;
    }
    
    return FFI_String_Create(buffer);
}

char* IRModule_ToString(const IRModule* module) {
    if (module == NULL) {
        return FFI_String_Create("null module");
    }
    
    char buffer[4096];
    snprintf(buffer, sizeof(buffer), "Module: %s\n", 
            module->name ? module->name : "unnamed");
    
    for (int i = 0; i < module->num_functions; i++) {
        if (module->functions[i]) {
            char* func_str = node_to_string((IRNode*)module->functions[i], 0);
            strcat(buffer, func_str);
            strcat(buffer, "\n");
            FFI_String_Free(func_str);
        }
    }
    
    return FFI_String_Create(buffer);
}

void IRModule_FreeString(char* str) {
    FFI_String_Free(str);
}
