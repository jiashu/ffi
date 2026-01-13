/*
 * IR Module - Container for functions
 */

#ifndef FFI_COMPILER_IR_MODULE_H
#define FFI_COMPILER_IR_MODULE_H

#include <ffi/compiler/ir_nodes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Forward declaration */
typedef struct IRModule IRModule;

/* IRModule - Container for functions */
struct IRModule {
    char* name;              /* Module name */
    FunctionNode** functions; /* Array of functions */
    int num_functions;       /* Number of functions */
};

/* Module management functions */
IRModule* IRModule_Create(const char* name);
void IRModule_Destroy(IRModule* module);
int IRModule_AddFunction(IRModule* module, FunctionNode* func);
int IRModule_RemoveFunction(IRModule* module, const char* func_name);
FunctionNode* IRModule_GetFunction(const IRModule* module, const char* func_name);
const char* IRModule_GetName(const IRModule* module);
int IRModule_GetNumFunctions(const IRModule* module);

#ifdef __cplusplus
}
#endif

#endif /* FFI_COMPILER_IR_MODULE_H */
