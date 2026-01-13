# Core FFI Library (C)

# Source files
set(CORE_SOURCES
    src/ffi_any.c
    src/ffi_object.c
    src/ffi_error.c
    src/ffi_registry.c
    src/ffi_function.c
    src/ffi_memory.c
)

# Header files
set(CORE_HEADERS
    include/ffi/ffi_any.h
    include/ffi/ffi_object.h
    include/ffi/ffi_error.h
    include/ffi/ffi_registry.h
    include/ffi/ffi_function.h
    include/ffi/ffi_memory.h
)

# Create static library
add_library(ffi_core STATIC ${CORE_SOURCES})

# Set include directories
target_include_directories(ffi_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Install headers
install(FILES ${CORE_HEADERS} DESTINATION include/ffi)

# Example programs
add_executable(simple_example ${CMAKE_SOURCE_DIR}/examples/simple_example.c)
target_link_libraries(simple_example ffi_core)

add_executable(cpp_simple_example ${CMAKE_SOURCE_DIR}/examples/cpp/simple_example.cpp)
target_link_libraries(cpp_simple_example ffi_cpp ffi_core)

add_executable(integration_example_cpp ${CMAKE_SOURCE_DIR}/examples/integration_example.cpp)
target_link_libraries(integration_example_cpp ffi_cpp ffi_core ffi_compiler)
