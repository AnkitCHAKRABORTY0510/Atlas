#pragma once

#include <llvm/IR/CFG.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/IR/BasicBlock.h>
#include <unordered_map>

namespace atlas::analysis{
    class CFGAnalyzer{
        public:
            void analyze(const llvm::Module& module);
        private:
            void analyzeFunction( const llvm::Function& function) ;
            void printSuccessors( const llvm::BasicBlock& basicBlock) ;
            void printBasicBlock( const llvm::BasicBlock& basicBlock) ;
            void printPredecessors( const llvm::BasicBlock& basicBlock) ;

            std::unordered_map<const llvm::BasicBlock*,std::size_t> basicBlockIDs;//map for basic block
    };
}
