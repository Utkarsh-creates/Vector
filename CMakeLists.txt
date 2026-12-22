
cmake_minimum_required(VERSION 3.20)

project(VECTOR
    VERSION 0.1.0
    DESCRIPTION "High-performance vector search engine"
    LANGUAGES CXX
)

# --------------------------------------------------
# C++ configuration
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
        "VECTOR requires a 64-bit compiler. Configure using x64 tools."
    )
endif()

# --------------------------------------------------
# Build options
# --------------------------------------------------

option(VECTOR_BUILD_DEMO "Build the VECTOR demo executable" OFF)
option(VECTOR_BUILD_PYTHON "Build the Python extension" ON)

# --------------------------------------------------
# Dependencies
# --------------------------------------------------

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(nlohmann_json)

# --------------------------------------------------
# Core library
# --------------------------------------------------

add_library(vector_core
    src/core/collection.cpp
    src/core/vec_io.cpp
)

target_include_directories(vector_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(vector_core
    PUBLIC
        nlohmann_json::nlohmann_json
)

target_compile_features(vector_core PUBLIC cxx_std_20)

# --------------------------------------------------
# Optional demo
# --------------------------------------------------

if(VECTOR_BUILD_DEMO)
    add_executable(vector_demo
        src/main.cpp
    )

    target_link_libraries(vector_demo
        PRIVATE
            vector_core
    )
endif()

# --------------------------------------------------
# Python extension
# --------------------------------------------------

if(VECTOR_BUILD_PYTHON)

    find_package(
        Python 3.13
        REQUIRED
        COMPONENTS Interpreter Development.Module
    )

    # Verify the architecture of the Python interpreter
    # selected by CMake. This also works in isolated
    # scikit-build environments.

    execute_process(
        COMMAND
            "${Python_EXECUTABLE}"
            -c "import struct; print(struct.calcsize('P'))"

        RESULT_VARIABLE VECTOR_PYTHON_CHECK_RESULT
        OUTPUT_VARIABLE VECTOR_PYTHON_POINTER_SIZE
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    if(NOT VECTOR_PYTHON_CHECK_RESULT EQUAL 0)
        message(FATAL_ERROR
            "Could not determine the Python interpreter architecture."
        )
    endif()

    if(NOT VECTOR_PYTHON_POINTER_SIZE STREQUAL "8")
        message(FATAL_ERROR
            "VECTOR requires 64-bit Python."
        )
    endif()

    message(STATUS
        "Python architecture: ${VECTOR_PYTHON_POINTER_SIZE} bytes"
    )

    # Locate pybind11 using the same Python interpreter

    execute_process(
        COMMAND
            "${Python_EXECUTABLE}"
            -m pybind11
            --cmakedir

        RESULT_VARIABLE PYBIND11_RESULT
        OUTPUT_VARIABLE PYBIND11_CMAKE_DIR
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    if(NOT PYBIND11_RESULT EQUAL 0)
        message(FATAL_ERROR
            "Could not locate pybind11. Install it with: pip install pybind11"
        )
    endif()

    find_package(
        pybind11
        CONFIG
        REQUIRED
        PATHS "${PYBIND11_CMAKE_DIR}"
        NO_DEFAULT_PATH
    )

    # Build the Python extension

    pybind11_add_module(
        _vector
        python/bindings/module.cpp
    )

    target_link_libraries(
        _vector
        PRIVATE
            vector_core
    )

    target_compile_features(_vector PRIVATE cxx_std_20)

    # Keep the extension and Python package together
    # in the build directory.

    set_target_properties(_vector PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY
            "${CMAKE_BINARY_DIR}/python/vector"

        RUNTIME_OUTPUT_DIRECTORY
            "${CMAKE_BINARY_DIR}/python/vector"
    )

    # Copy the Python package initializer

    add_custom_command(
        TARGET _vector
        POST_BUILD
        COMMAND
            ${CMAKE_COMMAND} -E copy_if_different
            "${PROJECT_SOURCE_DIR}/python/vector/__init__.py"
            "$<TARGET_FILE_DIR:_vector>/__init__.py"
        VERBATIM
    )

    # Install the extension into the vector package

    install(
        TARGETS _vector
        LIBRARY DESTINATION vector
        RUNTIME DESTINATION vector
    )

endif()
