/*
 * Pass Interface Implementation
 */

#include <ffi/compiler/pass.h>
#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

PassInfo* PassInfo_Create(const char* name, int opt_level, const char** required, int num_required, int traceable) {
    PassInfo* info = (PassInfo*)malloc(sizeof(PassInfo));
    if (info == NULL) {
        return NULL;
    }
    
    info->name = name ? FFI_String_Create(name) : NULL;
    info->opt_level = opt_level;
    info->num_required = num_required;
    info->traceable = traceable;
    info->required = NULL;
    
    if (num_required > 0 && required != NULL) {
        info->required = (char**)malloc(sizeof(char*) * num_required);
        for (int i = 0; i < num_required; i++) {
            info->required[i] = required[i] ? FFI_String_Create(required[i]) : NULL;
        }
    }
    
    return info;
}

void PassInfo_Destroy(PassInfo* info) {
    if (info == NULL) {
        return;
    }
    
    if (info->name) {
        FFI_String_Free(info->name);
    }
    
    if (info->required) {
        for (int i = 0; i < info->num_required; i++) {
            if (info->required[i]) {
                FFI_String_Free(info->required[i]);
            }
        }
        free(info->required);
    }
    
    free(info);
}

Pass* Pass_Create(PassInfo* info, PassFunction func) {
    if (info == NULL || func == NULL) {
        return NULL;
    }
    
    Pass* pass = (Pass*)malloc(sizeof(Pass));
    if (pass == NULL) {
        return NULL;
    }
    
    pass->info = info;
    pass->func = func;
    
    return pass;
}

void Pass_Destroy(Pass* pass) {
    if (pass == NULL) {
        return;
    }
    
    if (pass->info) {
        PassInfo_Destroy(pass->info);
    }
    
    free(pass);
}

IRModule* Pass_Run(Pass* pass, IRModule* module, void* context) {
    if (pass == NULL || pass->func == NULL || module == NULL) {
        return NULL;
    }
    
    return pass->func(module, context);
}

const PassInfo* Pass_GetInfo(const Pass* pass) {
    if (pass == NULL) {
        return NULL;
    }
    return pass->info;
}
