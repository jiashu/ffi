# C++ Tests

# Test executables
add_executable(test_any ${CMAKE_SOURCE_DIR}/tests/cpp/test_any.cpp)
target_link_libraries(test_any ffi_cpp ffi_core)

add_executable(test_exceptions ${CMAKE_SOURCE_DIR}/tests/cpp/test_exceptions.cpp)
target_link_libraries(test_exceptions ffi_cpp ffi_core)

add_executable(test_function ${CMAKE_SOURCE_DIR}/tests/cpp/test_function.cpp)
target_link_libraries(test_function ffi_cpp ffi_core)

# Add tests
add_test(NAME test_any COMMAND test_any)
add_test(NAME test_exceptions COMMAND test_exceptions)
add_test(NAME test_function COMMAND test_function)
