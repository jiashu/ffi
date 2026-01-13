# Python Bindings using PyBind11

# Find Python
find_package(Python3 COMPONENTS Interpreter Development REQUIRED)

# Fetch PyBind11
include(FetchContent)
FetchContent_Declare(
    pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11.git
    GIT_TAG v2.11.1
)
FetchContent_MakeAvailable(pybind11)

# Python module source
set(PYTHON_SOURCES
    src/python_bindings.cpp
)

# Create Python module
pybind11_add_module(ffi_python ${PYTHON_SOURCES})

# Link with core library
target_link_libraries(ffi_python PRIVATE ffi_core)

# Set include directories
target_include_directories(ffi_python PRIVATE
    ${CMAKE_SOURCE_DIR}/core/include
    ${CMAKE_SOURCE_DIR}/python/src
)

# Set module name
set_target_properties(ffi_python PROPERTIES
    OUTPUT_NAME "ffi"
    SUFFIX ".so"
)
