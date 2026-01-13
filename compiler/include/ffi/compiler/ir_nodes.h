/*
 * Basic IR Node Types
 */

#ifndef FFI_COMPILER_IR_NODES_H
#define FFI_COMPILER_IR_NODES_H

#include <ffi/compiler/ir_node.h>
#include <ffi/ffi_any.h>

#ifdef __cplusplus
extern "C" {
#endif

/* VariableNode - Represents a variable */
typedef struct {
    IRNode base;
    char* var_name;
    int32_t var_type;  /* Type identifier */
} VariableNode;

/* ConstantNode - Represents a constant value */
typedef struct {
    IRNode base;
    FFIAny value;  /* The constant value */
} ConstantNode;

/* CallNode - Represents a function call */
typedef struct {
    IRNode base;
    char* func_name;      /* Function being called */
    IRNode** args;        /* Array of argument nodes */
    int num_args;         /* Number of arguments */
    int32_t return_type;  /* Return type */
} CallNode;

/* FunctionNode - Represents a function definition */
typedef struct {
    IRNode base;
    char* func_name;           /* Function name */
    VariableNode** params;     /* Array of parameters */
    int num_params;            /* Number of parameters */
    IRNode* body;              /* Function body (expression) */
    int32_t return_type;       /* Return type */
} FunctionNode;

/* Creation functions */
VariableNode* VariableNode_Create(const char* name, int32_t type);
void VariableNode_Destroy(VariableNode* node);

ConstantNode* ConstantNode_Create(const FFIAny* value);
void ConstantNode_Destroy(ConstantNode* node);

CallNode* CallNode_Create(const char* func_name, int32_t return_type);
void CallNode_AddArg(CallNode* node, IRNode* arg);
void CallNode_Destroy(CallNode* node);

FunctionNode* FunctionNode_Create(const char* name, int32_t return_type);
void FunctionNode_AddParam(FunctionNode* node, VariableNode* param);
void FunctionNode_SetBody(FunctionNode* node, IRNode* body);
void FunctionNode_Destroy(FunctionNode* node);

#ifdef __cplusplus
}
#endif

#endif /* FFI_COMPILER_IR_NODES_H */
