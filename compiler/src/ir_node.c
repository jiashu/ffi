/*
 * IR Node Base Implementation
 */

#include <ffi/compiler/ir_node.h>
#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

static void ir_node_deleter(FFIObject* obj) {
    IRNode* node = (IRNode*)obj;
    if (node->name) {
        FFI_String_Free(node->name);
        node->name = NULL;
    }
}

IRNode* IRNode_Create(IRNodeType node_type, const char* name) {
    IRNode* node = (IRNode*)FFIObject_Create(
        (FFIObjectType)node_type,
        ir_node_deleter,
        sizeof(IRNode)
    );
    
    if (node == NULL) {
        return NULL;
    }
    
    node->node_type = node_type;
    node->name = NULL;
    
    if (name != NULL) {
        node->name = FFI_String_Create(name);
    }
    
    return node;
}

void IRNode_Destroy(IRNode* node) {
    if (node) {
        FFIObject_DecRef((FFIObject*)node);
    }
}

IRNodeType IRNode_GetType(const IRNode* node) {
    if (node == NULL) {
        return 0;
    }
    return node->node_type;
}

const char* IRNode_GetName(const IRNode* node) {
    if (node == NULL) {
        return NULL;
    }
    return node->name;
}

void IRNode_SetName(IRNode* node, const char* name) {
    if (node == NULL) {
        return;
    }
    
    if (node->name) {
        FFI_String_Free(node->name);
    }
    
    if (name != NULL) {
        node->name = FFI_String_Create(name);
    } else {
        node->name = NULL;
    }
}
