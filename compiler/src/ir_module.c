/*
 * IR Module Implementation
 */

#include <ffi/compiler/ir_module.h>
#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

IRModule* IRModule_Create(const char* name) {
    IRModule* module = (IRModule*)malloc(sizeof(IRModule));
    if (module == NULL) {
        return NULL;
    }
    
    module->name = name ? FFI_String_Create(name) : NULL;
    module->functions = NULL;
    module->num_functions = 0;
    
    return module;
}

void IRModule_Destroy(IRModule* module) {
    if (module == NULL) {
        return;
    }
    
    if (module->name) {
        FFI_String_Free(module->name);
    }
    
    // Destroy all functions
    for (int i = 0; i < module->num_functions; i++) {
        if (module->functions[i]) {
            FunctionNode_Destroy(module->functions[i]);
        }
    }
    
    if (module->functions) {
        free(module->functions);
    }
    
    free(module);
}

int IRModule_AddFunction(IRModule* module, FunctionNode* func) {
    if (module == NULL || func == NULL) {
        return -1;
    }
    
    // Check if function with same name already exists
    if (IRModule_GetFunction(module, func->func_name) != NULL) {
        return -1;  // Function already exists
    }
    
    // Increment reference count
    FFIObject_IncRef((FFIObject*)func);
    
    // Reallocate functions array
    module->functions = (FunctionNode**)realloc(
        module->functions,
        sizeof(FunctionNode*) * (module->num_functions + 1)
    );
    module->functions[module->num_functions] = func;
    module->num_functions++;
    
    return 0;
}

int IRModule_RemoveFunction(IRModule* module, const char* func_name) {
    if (module == NULL || func_name == NULL) {
        return -1;
    }
    
    // Find function
    for (int i = 0; i < module->num_functions; i++) {
        if (module->functions[i] && 
            module->functions[i]->func_name &&
            strcmp(module->functions[i]->func_name, func_name) == 0) {
            // Found it - decrement reference and remove
            FunctionNode_Destroy(module->functions[i]);
            
            // Shift remaining functions
            for (int j = i; j < module->num_functions - 1; j++) {
                module->functions[j] = module->functions[j + 1];
            }
            module->num_functions--;
            
            // Reallocate array
            if (module->num_functions > 0) {
                module->functions = (FunctionNode**)realloc(
                    module->functions,
                    sizeof(FunctionNode*) * module->num_functions
                );
            } else {
                free(module->functions);
                module->functions = NULL;
            }
            
            return 0;
        }
    }
    
    return -1;  // Function not found
}

FunctionNode* IRModule_GetFunction(const IRModule* module, const char* func_name) {
    if (module == NULL || func_name == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < module->num_functions; i++) {
        if (module->functions[i] && 
            module->functions[i]->func_name &&
            strcmp(module->functions[i]->func_name, func_name) == 0) {
            return module->functions[i];
        }
    }
    
    return NULL;
}

const char* IRModule_GetName(const IRModule* module) {
    if (module == NULL) {
        return NULL;
    }
    return module->name;
}

int IRModule_GetNumFunctions(const IRModule* module) {
    if (module == NULL) {
        return 0;
    }
    return module->num_functions;
}
