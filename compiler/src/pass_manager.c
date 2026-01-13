/*
 * Pass Manager Implementation
 */

#include <ffi/compiler/pass_manager.h>
#include <stdlib.h>

PassManager* PassManager_Create(void) {
    PassManager* manager = (PassManager*)malloc(sizeof(PassManager));
    if (manager == NULL) {
        return NULL;
    }
    
    manager->passes = NULL;
    manager->num_passes = 0;
    
    return manager;
}

void PassManager_Destroy(PassManager* manager) {
    if (manager == NULL) {
        return;
    }
    
    // Note: We don't destroy passes here as they may be shared
    // The caller is responsible for managing pass lifetimes
    
    if (manager->passes) {
        free(manager->passes);
    }
    
    free(manager);
}

int PassManager_AddPass(PassManager* manager, Pass* pass) {
    if (manager == NULL || pass == NULL) {
        return -1;
    }
    
    // Reallocate passes array
    manager->passes = (Pass**)realloc(
        manager->passes,
        sizeof(Pass*) * (manager->num_passes + 1)
    );
    manager->passes[manager->num_passes] = pass;
    manager->num_passes++;
    
    return 0;
}

IRModule* PassManager_Run(PassManager* manager, IRModule* module, void* context) {
    if (manager == NULL || module == NULL) {
        return NULL;
    }
    
    IRModule* current_module = module;
    
    // Run passes sequentially
    for (int i = 0; i < manager->num_passes; i++) {
        if (manager->passes[i] == NULL) {
            continue;
        }
        
        current_module = Pass_Run(manager->passes[i], current_module, context);
        if (current_module == NULL) {
            return NULL;  // Pass failed
        }
    }
    
    return current_module;
}

int PassManager_GetNumPasses(const PassManager* manager) {
    if (manager == NULL) {
        return 0;
    }
    return manager->num_passes;
}
