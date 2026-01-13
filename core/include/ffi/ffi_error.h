/*
 * Error Handling - Thread-Local Storage based error propagation
 */

#ifndef FFI_ERROR_H
#define FFI_ERROR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Set error message (returns -1 to indicate error) */
int FFI_SetError(const char* message);

/* Get error message (returns NULL if no error) */
const char* FFI_GetError(void);

/* Clear error state */
void FFI_ClearError(void);

#ifdef __cplusplus
}
#endif

#endif /* FFI_ERROR_H */
