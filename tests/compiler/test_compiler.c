/*
 * Basic test for compiler infrastructure
 */

#include <ffi/compiler/ir_nodes.h>
#include <ffi/compiler/ir_module.h>
#include <ffi/compiler/pass.h>
#include <ffi/compiler/pass_manager.h>
#include <ffi/compiler/ir_serialize.h>
#include <ffi/ffi_any.h>
#include <assert.h>
#include <stdio.h>

/* Simple pass that does nothing (identity pass) */
IRModule* identity_pass(IRModule* module, void* context) {
    (void)context;
    return module;  // Just return the module unchanged
}

int main(void) {
    printf("Testing Compiler Infrastructure\n");
    printf("================================\n\n");
    
    // Create a simple module
    printf("1. Creating IR module...\n");
    IRModule* module = IRModule_Create("test_module");
    assert(module != NULL);
    printf("   Module created: %s\n", IRModule_GetName(module));
    
    // Create a function
    printf("\n2. Creating function...\n");
    FunctionNode* func = FunctionNode_Create("add", 1);  // return type 1 = int
    assert(func != NULL);
    
    // Add parameters
    VariableNode* param1 = VariableNode_Create("a", 1);
    VariableNode* param2 = VariableNode_Create("b", 1);
    FunctionNode_AddParam(func, param1);
    FunctionNode_AddParam(func, param2);
    
    // Create function body: add(a, b)
    // Create new variable nodes for the call arguments (they reference the same names)
    VariableNode* arg1 = VariableNode_Create("a", 1);
    VariableNode* arg2 = VariableNode_Create("b", 1);
    CallNode* call = CallNode_Create("add", 1);
    CallNode_AddArg(call, (IRNode*)arg1);
    CallNode_AddArg(call, (IRNode*)arg2);
    FunctionNode_SetBody(func, (IRNode*)call);
    
    // Now we can destroy the original param variables since func owns them
    // But actually, func->params holds references, so we shouldn't destroy them
    // The function will clean them up when destroyed
    
    // Add function to module
    assert(IRModule_AddFunction(module, func) == 0);
    printf("   Function added to module\n");
    printf("   Module has %d functions\n", IRModule_GetNumFunctions(module));
    
    // Test serialization
    printf("\n3. Testing serialization...\n");
    char* str = IRModule_ToString(module);
    assert(str != NULL);
    printf("   Serialized module:\n%s\n", str);
    IRModule_FreeString(str);
    
    // Create a pass
    printf("\n4. Creating pass...\n");
    PassInfo* info = PassInfo_Create("identity", 0, NULL, 0, 1);
    Pass* pass = Pass_Create(info, identity_pass);
    assert(pass != NULL);
    printf("   Pass created: %s\n", pass->info->name);
    
    // Create pass manager
    printf("\n5. Creating pass manager...\n");
    PassManager* manager = PassManager_Create();
    assert(manager != NULL);
    assert(PassManager_AddPass(manager, pass) == 0);
    printf("   Pass manager created with %d passes\n", PassManager_GetNumPasses(manager));
    
    // Run pass
    printf("\n6. Running pass...\n");
    IRModule* result = PassManager_Run(manager, module, NULL);
    assert(result != NULL);
    printf("   Pass executed successfully\n");
    
    // Cleanup
    printf("\n7. Cleaning up...\n");
    PassManager_Destroy(manager);
    Pass_Destroy(pass);  // This will also destroy PassInfo
    IRModule_Destroy(module);
    printf("   Cleanup complete\n");
    
    printf("\nAll compiler infrastructure tests passed!\n");
    return 0;
}
