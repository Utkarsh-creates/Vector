cmake_minimum_required(VERSION 3.20)

project(VECTOR
    VERSION 0.1.0
    DESCRIPTION "High Performance Vector Search Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(vector_engine
    src/main.cpp
    src/core/collection.cpp
    src/core/vec_io.cpp

)

target_include_directories(vector_engine
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)
target_link_libraries(vector_engine PRIVATE shell32)