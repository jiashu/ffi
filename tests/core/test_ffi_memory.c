/*
 * Tests for Memory Management
 */

#include <ffi/ffi_memory.h>
#include <assert.h>
#include <string.h>

static void test_string_create(void) {
    char* str = FFI_String_Create("hello");
    assert(str != NULL);
    assert(strcmp(str, "hello") == 0);
    FFI_String_Free(str);
}

static void test_string_copy(void) {
    char* str1 = FFI_String_Create("world");
    char* str2 = FFI_String_Copy(str1);
    assert(str2 != NULL);
    assert(strcmp(str2, "world") == 0);
    assert(str1 != str2);  /* Should be different pointers */
    FFI_String_Free(str1);
    FFI_String_Free(str2);
}

static void test_string_free_null(void) {
    FFI_String_Free(NULL);  /* Should not crash */
}

int main(void) {
    test_string_create();
    test_string_copy();
    test_string_free_null();
    return 0;
}
