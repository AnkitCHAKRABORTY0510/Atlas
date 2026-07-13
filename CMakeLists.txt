cmake_minimum_required(VERSION 3.29)

project(
    Atlas
    VERSION 0.1.0
    DESCRIPTION "LLVM Static Analysis Platform"
    LANGUAGES CXX
)

add_executable(
    atlas
    src/main.cpp
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)