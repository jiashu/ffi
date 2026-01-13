/*
 * Pass Interface - Base for compiler passes
 */

#ifndef FFI_COMPILER_PASS_H
#define FFI_COMPILER_PASS_H

#include <ffi/compiler/ir_module.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Forward declarations */
typedef struct PassInfo PassInfo;
typedef struct Pass Pass;

/* PassInfo - Metadata about a pass */
struct PassInfo {
    char* name;              /* Pass name */
    int opt_level;           /* Optimization level (0-3) */
    char** required;         /* Array of required pass names */
    int num_required;       /* Number of required passes */
    int traceable;          /* Whether pass is traceable */
};

/* PassFunction - Function signature for a pass */
typedef IRModule* (*PassFunction)(IRModule* module, void* context);

/* Pass - A compiler pass */
struct Pass {
    PassInfo* info;          /* Pass metadata */
    PassFunction func;       /* Pass function */
};

/* Pass management functions */
PassInfo* PassInfo_Create(const char* name, int opt_level, const char** required, int num_required, int traceable);
void PassInfo_Destroy(PassInfo* info);

Pass* Pass_Create(PassInfo* info, PassFunction func);
void Pass_Destroy(Pass* pass);
IRModule* Pass_Run(Pass* pass, IRModule* module, void* context);
const PassInfo* Pass_GetInfo(const Pass* pass);

#ifdef __cplusplus
}
#endif

#endif /* FFI_COMPILER_PASS_H */
