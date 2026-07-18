#include "atlas/analysis/CFGAnalyzer.hpp"

#include <llvm/IR/CFG.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

namespace atlas::analysis
{

void CFGAnalyzer::analyze(const llvm::Module& module)
{
    llvm::outs() << "\n";
    llvm::outs() << "=========================================\n";
    llvm::outs() << "            CFG ANALYZER\n";
    llvm::outs() << "=========================================\n\n";

    for (const auto& function : module)
    {
        analyzeFunction(function);
    }
}

void CFGAnalyzer::analyzeFunction(const llvm::Function& function) 
{
    if (function.isDeclaration())
        return;

    basicBlockIDs.clear();

    std::size_t blockID = 0;

    for (const auto& basicBlock : function)
    {
        basicBlockIDs.emplace(&basicBlock, blockID++);
    }

    llvm::outs() << "Function : " << function.getName() << "\n\n";

    for (const auto& basicBlock : function)
    {
        printBasicBlock(basicBlock);
    }

    llvm::outs() << "\n";
}

void CFGAnalyzer::printBasicBlock(
    const llvm::BasicBlock& basicBlock) 
{
    llvm::outs() << "----------------------------------------\n";

    llvm::outs()
        << "Basic Block : BB"
        << basicBlockIDs.at(&basicBlock);

    if (basicBlock.hasName())
    {
        llvm::outs()
            << " ("
            << basicBlock.getName()
            << ")";
    }

    llvm::outs() << "\n";

    printSuccessors(basicBlock);
    printPredecessors(basicBlock);

    llvm::outs() << "\n";
}

void CFGAnalyzer::printSuccessors(
    const llvm::BasicBlock& basicBlock) 
{
    llvm::outs() << "Successors\n";

    int index = 1;

    for (const llvm::BasicBlock* successor :
         llvm::successors(&basicBlock))
    {
        llvm::outs()
            << "    ["
            << index++
            << "] BB"
            << basicBlockIDs.at(successor);

        if (successor->hasName())
        {
            llvm::outs()
                << " ("
                << successor->getName()
                << ")";
        }

        llvm::outs() << "\n";
    }

    if (index == 1)
    {
        llvm::outs() << "    None\n";
    }
}

void CFGAnalyzer::printPredecessors(
    const llvm::BasicBlock& basicBlock) 
{
    llvm::outs() << "Predecessors\n";

    int index = 1;

    for (const llvm::BasicBlock* predecessor :
         llvm::predecessors(&basicBlock))
    {
        llvm::outs()
            << "    ["
            << index++
            << "] BB"
            << basicBlockIDs.at(predecessor);

        if (predecessor->hasName())
        {
            llvm::outs()
                << " ("
                << predecessor->getName()
                << ")";
        }

        llvm::outs() << "\n";
    }

    if (index == 1)
    {
        llvm::outs() << "    None\n";
    }
}

} // namespace atlas::analysis