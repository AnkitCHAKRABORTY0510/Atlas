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

    //loading .ll file
    auto module = loader.load("../test_programs/simple-program.ll", context);
    
    analyzer.analyze(*module);//call analyzer
    instructionAnalyzer.analyze(*module);
    defUseAnalyzer.analyze(*module);
    
    return 0;
}