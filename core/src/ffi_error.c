/*
 * Error Handling Implementation
 */

#include <ffi/ffi_error.h>
#include <string.h>

/* Thread-local storage for error messages */
#define FFI_MAX_ERROR_LEN 512
static __thread char tls_error_message[FFI_MAX_ERROR_LEN] = {0};

int FFI_SetError(const char* message) {
    if (message == NULL) {
        tls_error_message[0] = '\0';
        return -1;
    }
    
    size_t len = strlen(message);
    if (len >= FFI_MAX_ERROR_LEN) {
        len = FFI_MAX_ERROR_LEN - 1;
    }
    
    strncpy(tls_error_message, message, len);
    tls_error_message[len] = '\0';
    
    return -1;  /* Return -1 to indicate error */
}

const char* FFI_GetError(void) {
    if (tls_error_message[0] == '\0') {
        return NULL;
    }
    return tls_error_message;
}

void FFI_ClearError(void) {
    tls_error_message[0] = '\0';
}
