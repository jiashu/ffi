cmake_minimum_required(VERSION 3.15)
project(ffi-prototype VERSION 0.1.0 LANGUAGES C CXX)

# Set C and C++ standards
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler flags
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-g -O0)
    else()
        add_compile_options(-O2)
    endif()
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/core/include)
include_directories(${CMAKE_SOURCE_DIR}/cpp/include)
include_directories(${CMAKE_SOURCE_DIR}/compiler/include)

# Add subdirectories
add_subdirectory(core)
add_subdirectory(cpp)
add_subdirectory(compiler)
add_subdirectory(python)
add_subdirectory(tests/core)
add_subdirectory(tests/cpp)
add_subdirectory(tests/compiler)

# Enable testing
enable_testing()
