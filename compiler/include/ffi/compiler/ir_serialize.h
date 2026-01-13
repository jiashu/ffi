/*
 * IR Serialization - Pretty printing and basic parsing
 */

#ifndef FFI_COMPILER_IR_SERIALIZE_H
#define FFI_COMPILER_IR_SERIALIZE_H

#include <ffi/compiler/ir_module.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert IR module to string (pretty print) */
char* IRModule_ToString(const IRModule* module);

/* Free string returned by IRModule_ToString */
void IRModule_FreeString(char* str);

#ifdef __cplusplus
}
#endif

#endif /* FFI_COMPILER_IR_SERIALIZE_H */
