#pragma once

#include <llvm/IR/Instruction.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/User.h>

namespace atlas::analysis
{

    class DefUseAnalyzer{
        public:
            void analyze(const ::llvm::Module& module);

        private:
            void analyzeFunction(const ::llvm::Function& function) const;
            void analyzeBasicBlock(const ::llvm::BasicBlock& basicBlock) const;
            void analyzeInstruction(const ::llvm::Instruction& instruction) const;
            void printUser(const ::llvm::User* user) const;
            
    };

}