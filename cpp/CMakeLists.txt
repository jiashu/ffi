# C++ Wrapper API (Header-only library)

# This is a header-only library, so we just need to set up the include directory
# No source files to compile

add_library(ffi_cpp INTERFACE)

target_include_directories(ffi_cpp INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Link with core library
target_link_libraries(ffi_cpp INTERFACE ffi_core)

# Set C++ standard
target_compile_features(ffi_cpp INTERFACE cxx_std_17)
