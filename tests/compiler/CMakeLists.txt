# Compiler Tests

add_executable(test_compiler ${CMAKE_SOURCE_DIR}/tests/compiler/test_compiler.c)
target_link_libraries(test_compiler ffi_compiler ffi_core)

add_test(NAME test_compiler COMMAND test_compiler)
