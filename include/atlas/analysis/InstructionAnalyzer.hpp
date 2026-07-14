#pragma once

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Module.h>

namespace atlas::analysis{

class InstructionAnalyzer{
    public:
        void analyze(const ::llvm::Module& module);

    private:
        void printFunction(const ::llvm::Function& function) const;
        void printBasicBlock(const ::llvm::BasicBlock& basicBlock) const;
        void printInstruction(const ::llvm::Instruction& instruction) const;
        void printOperand(const ::llvm::Value* value,unsigned index) const;
    };

} // namespace atlas::analysis