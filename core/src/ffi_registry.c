/*
 * Function Registry Implementation
 */

#include <ffi/ffi_registry.h>
#include <ffi/ffi_error.h>
#include <ffi/ffi_memory.h>
#include <string.h>
#include <stdlib.h>

/* Registry entry */
typedef struct {
    char* name;
    PackedFunction func;
} RegistryEntry;

/* Simple registry implementation (fixed size for prototype) */
#define MAX_REGISTRY_SIZE 256
static RegistryEntry registry[MAX_REGISTRY_SIZE];
static int registry_count = 0;
static int registry_initialized = 0;

/* Simple initialization */
static void init_registry(void) {
    if (registry_initialized) {
        return;
    }
    for (int i = 0; i < MAX_REGISTRY_SIZE; i++) {
        registry[i].name = NULL;
        registry[i].func = NULL;
    }
    registry_initialized = 1;
}

int FFI_RegisterFunction(const char* name, PackedFunction func) {
    if (name == NULL || func == NULL) {
        FFI_SetError("Invalid arguments: name or function is NULL");
        return -1;
    }
    
    init_registry();
    
    /* Check if already registered */
    for (int i = 0; i < registry_count; i++) {
        if (registry[i].name != NULL && strcmp(registry[i].name, name) == 0) {
            FFI_SetError("Function already registered");
            return -1;
        }
    }
    
    /* Check if registry is full */
    if (registry_count >= MAX_REGISTRY_SIZE) {
        FFI_SetError("Function registry is full");
        return -1;
    }
    
    /* Register the function */
    registry[registry_count].name = FFI_String_Create(name);
    if (registry[registry_count].name == NULL) {
        FFI_SetError("Failed to allocate memory for function name");
        return -1;
    }
    registry[registry_count].func = func;
    registry_count++;
    
    return 0;
}

PackedFunction FFI_GetFunction(const char* name) {
    if (name == NULL) {
        return NULL;
    }
    
    init_registry();
    
    /* Look up function */
    for (int i = 0; i < registry_count; i++) {
        if (registry[i].name != NULL && strcmp(registry[i].name, name) == 0) {
            return registry[i].func;
        }
    }
    
    return NULL;
}

int FFI_UnregisterFunction(const char* name) {
    if (name == NULL) {
        FFI_SetError("Invalid argument: name is NULL");
        return -1;
    }
    
    init_registry();
    
    /* Find and remove function */
    for (int i = 0; i < registry_count; i++) {
        if (registry[i].name != NULL && strcmp(registry[i].name, name) == 0) {
            FFI_String_Free(registry[i].name);
            registry[i].name = NULL;
            registry[i].func = NULL;
            return 0;
        }
    }
    
    FFI_SetError("Function not found in registry");
    return -1;
}
