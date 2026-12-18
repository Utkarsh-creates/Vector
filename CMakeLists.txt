
cmake_minimum_required(VERSION 3.20)

project(VECTOR
    VERSION 0.1.0
    DESCRIPTION "High Performance Vector Search Engine"
    LANGUAGES CXX
)

# --------------------------------------------------
# C++ Configuration
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --------------------------------------------------
# Build Options
# --------------------------------------------------

option(VECTOR_BUILD_DEMO "Build the desktop demo" ON)
option(VECTOR_BUILD_PYTHON "Build Python bindings" OFF)

# --------------------------------------------------
# VECTOR Core Library
# --------------------------------------------------

add_library(vector_core
    src/core/collection.cpp
    src/core/vec_io.cpp
)

target_include_directories(vector_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# --------------------------------------------------
# Desktop Demo
# --------------------------------------------------

if(VECTOR_BUILD_DEMO)

    add_executable(vector_engine
        src/main.cpp
    )

    target_link_libraries(vector_engine
        PRIVATE
            vector_core
            shell32
    )

endif()

# --------------------------------------------------
# Python Bindings
# --------------------------------------------------

if(VECTOR_BUILD_PYTHON)

    find_package(Python REQUIRED COMPONENTS
        Interpreter
        Development.Module
    )

    execute_process(
        COMMAND "${Python_EXECUTABLE}" -m pybind11 --cmakedir
        OUTPUT_VARIABLE pybind11_DIR
        OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY
    )

    find_package(pybind11 CONFIG REQUIRED)

    pybind11_add_module(_vector
        python/bindings/module.cpp
    )

    target_link_libraries(_vector
        PRIVATE
            vector_core
    )

    install(TARGETS _vector
        LIBRARY DESTINATION vector
        RUNTIME DESTINATION vector
    )

endif()
