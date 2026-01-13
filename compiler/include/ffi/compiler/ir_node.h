/*
 * IR Node Base - Base structure for all IR nodes
 */

#ifndef FFI_COMPILER_IR_NODE_H
#define FFI_COMPILER_IR_NODE_H

#include <ffi/ffi_object.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Node type identifiers */
typedef enum {
    IR_NODE_VARIABLE = 1,
    IR_NODE_CONSTANT = 2,
    IR_NODE_CALL = 3,
    IR_NODE_FUNCTION = 4,
} IRNodeType;

/* Forward declaration */
typedef struct IRNode IRNode;

/* 
 * IRNode - Base structure for all IR nodes
 * Extends FFIObject for reference counting
 */
struct IRNode {
    FFIObject header;      /* Must be first - extends FFIObject */
    IRNodeType node_type;  /* Type of this node */
    char* name;            /* Optional name for the node */
};

/* Node management functions */
IRNode* IRNode_Create(IRNodeType node_type, const char* name);
void IRNode_Destroy(IRNode* node);
IRNodeType IRNode_GetType(const IRNode* node);
const char* IRNode_GetName(const IRNode* node);
void IRNode_SetName(IRNode* node, const char* name);

#ifdef __cplusplus
}
#endif

#endif /* FFI_COMPILER_IR_NODE_H */
