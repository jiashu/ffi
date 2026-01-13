# Core Library Tests

# Test executables
add_executable(test_ffi_any ${CMAKE_SOURCE_DIR}/tests/core/test_ffi_any.c)
target_link_libraries(test_ffi_any ffi_core)

add_executable(test_ffi_object ${CMAKE_SOURCE_DIR}/tests/core/test_ffi_object.c)
target_link_libraries(test_ffi_object ffi_core)

add_executable(test_ffi_error ${CMAKE_SOURCE_DIR}/tests/core/test_ffi_error.c)
target_link_libraries(test_ffi_error ffi_core)

add_executable(test_ffi_registry ${CMAKE_SOURCE_DIR}/tests/core/test_ffi_registry.c)
target_link_libraries(test_ffi_registry ffi_core)

add_executable(test_ffi_function ${CMAKE_SOURCE_DIR}/tests/core/test_ffi_function.c)
target_link_libraries(test_ffi_function ffi_core)

add_executable(test_ffi_memory ${CMAKE_SOURCE_DIR}/tests/core/test_ffi_memory.c)
target_link_libraries(test_ffi_memory ffi_core)

# Add tests
add_test(NAME test_ffi_any COMMAND test_ffi_any)
add_test(NAME test_ffi_object COMMAND test_ffi_object)
add_test(NAME test_ffi_error COMMAND test_ffi_error)
add_test(NAME test_ffi_registry COMMAND test_ffi_registry)
add_test(NAME test_ffi_function COMMAND test_ffi_function)
add_test(NAME test_ffi_memory COMMAND test_ffi_memory)
