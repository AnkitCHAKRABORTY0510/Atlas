#include <iostream>
#include <llvm/IR/Module.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/IR/LLVMContext.h>
#include "atlas/ir/IRLoader.hpp"
#include "atlas/analysis/ModuleAnalyzer.hpp"
#include "atlas/analysis/InstructionAnalyzer.hpp"
#include "atlas/analysis/DefUseAnalyzer.hpp"
#include "atlas/analysis/CFGAnalyzer.hpp"
#include "atlas/graph/ControlFlowGraph.hpp"

int main()
{
    std::cout << "Atlas-Static Analysis Platform\n";
    // llvm::outs() << "Hello from LLVM---LLVM--working!\n";

    llvm::SMDiagnostic error;
    llvm::LLVMContext context;
    atlas::ir::IRLoader loader;
    atlas::analysis::ModuleAnalyzer analyzer;//load the module
    atlas::analysis::InstructionAnalyzer instructionAnalyzer;//load the module
    atlas::analysis::DefUseAnalyzer defUseAnalyzer;
    atlas::analysis::CFGAnalyzer cfgAnalyzer;
    //loading .ll file
    auto module = loader.load("../test_programs/while-loop.ll", context);
    
    analyzer.analyze(*module);//call analyzer
    instructionAnalyzer.analyze(*module);
    defUseAnalyzer.analyze(*module);
    cfgAnalyzer.analyze(*module);

    atlas::graph::ControlFlowGraph graph;
    atlas::graph::CFGNode node;
    node.id = 0;
    graph.addNode(node);
    std::cout << graph.size();


    return 0;
}