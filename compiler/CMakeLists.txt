# Compiler Infrastructure Library

# Source files
set(COMPILER_SOURCES
    src/ir_node.c
    src/ir_nodes.c
    src/ir_module.c
    src/pass.c
    src/pass_manager.c
    src/ir_serialize.c
)

# Header files
set(COMPILER_HEADERS
    include/ffi/compiler/ir_node.h
    include/ffi/compiler/ir_nodes.h
    include/ffi/compiler/ir_module.h
    include/ffi/compiler/pass.h
    include/ffi/compiler/pass_manager.h
    include/ffi/compiler/ir_serialize.h
)

# Create static library
add_library(ffi_compiler STATIC ${COMPILER_SOURCES})

# Link with core library
target_link_libraries(ffi_compiler PUBLIC ffi_core)

# Set include directories
target_include_directories(ffi_compiler PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Install headers
install(FILES ${COMPILER_HEADERS} DESTINATION include/ffi/compiler)
