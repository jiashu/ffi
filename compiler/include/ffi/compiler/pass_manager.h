/*
 * Pass Manager - Orchestrates pass execution
 */

#ifndef FFI_COMPILER_PASS_MANAGER_H
#define FFI_COMPILER_PASS_MANAGER_H

#include <ffi/compiler/pass.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Forward declaration */
typedef struct PassManager PassManager;

/* PassManager - Manages and executes passes */
struct PassManager {
    Pass** passes;      /* Array of passes */
    int num_passes;    /* Number of passes */
};

/* PassManager functions */
PassManager* PassManager_Create(void);
void PassManager_Destroy(PassManager* manager);
int PassManager_AddPass(PassManager* manager, Pass* pass);
IRModule* PassManager_Run(PassManager* manager, IRModule* module, void* context);
int PassManager_GetNumPasses(const PassManager* manager);

#ifdef __cplusplus
}
#endif

#endif /* FFI_COMPILER_PASS_MANAGER_H */
