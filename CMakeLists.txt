cmake_minimum_required(VERSION 3.29)

project(
    Atlas
    VERSION 0.1.0
    DESCRIPTION "LLVM Static Analysis Platform"
    LANGUAGES C CXX
)

find_package(LLVM REQUIRED CONFIG)

include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

message(STATUS "LLVM Version : ${LLVM_PACKAGE_VERSION}")
message(STATUS "LLVM Include : ${LLVM_INCLUDE_DIRS}")

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

add_executable(
    atlas
    src/main.cpp
)

llvm_map_components_to_libnames(LLVM_LIBS Support)

target_link_libraries(
    atlas
    PRIVATE
    ${LLVM_LIBS}
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)