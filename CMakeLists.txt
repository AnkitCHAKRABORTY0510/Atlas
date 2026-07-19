cmake_minimum_required(VERSION 3.29)

project(
    Atlas
    VERSION 0.1.0
    DESCRIPTION "LLVM Static Analysis Platform"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(LLVM REQUIRED CONFIG)

include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

message(STATUS "LLVM Version : ${LLVM_PACKAGE_VERSION}")

add_executable(atlas
    src/main.cpp
    
    src/ir/IRLoader.cpp
    
    src/analysis/ModuleAnalyzer.cpp
    src/analysis/InstructionAnalyzer.cpp
    src/analysis/DefUseAnalyzer.cpp
    src/analysis/CFGBuilder.cpp
    src/analysis/DominatorAnalysis.cpp
    src/analysis/DominatorPrinter.cpp
    src/analysis/DominatorTree.cpp
    src/analysis/DominatorTreePrinter.cpp
    
    src/graph/CFGPrinter.cpp
    src/graph/ControlFlowGraph.cpp
    src/graph/TraversalPrinter.cpp

    src/algorithms/GraphTraversal.cpp
)

target_include_directories(atlas
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${LLVM_INCLUDE_DIRS}
)

llvm_map_components_to_libnames(
    LLVM_LIBS
    Support
    Core
    IRReader
)


target_link_libraries(
    atlas
    PRIVATE
    ${LLVM_LIBS}
)