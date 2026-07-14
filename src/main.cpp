#include <iostream>

#include <llvm/IR/Module.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/IR/LLVMContext.h>
#include "atlas/ir/IRLoader.hpp"


int main()
{
    std::cout << "Atlas-Static Analysis Platform\n";
    llvm::outs() << "Hello from LLVM---LLVM--working!\n";

    llvm::SMDiagnostic error;
    llvm::LLVMContext context;
    atlas::ir::IRLoader loader;

    //loading .ll file
    auto module = loader.load("../test_programs/hello.ll", context);

    return 0;
}