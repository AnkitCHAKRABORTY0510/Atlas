#include "atlas/analysis/InstructionAnalyzer.hpp"
#include <llvm/Support/raw_ostream.h>
#include <llvm/IR/Value.h>
#include <llvm/IR/Argument.h>
#include <llvm/IR/Constant.h>
#include <llvm/IR/Instruction.h>

namespace atlas::analysis{

    void InstructionAnalyzer::analyze(const ::llvm::Module& module){
        llvm::outs() << "\n";
        llvm::outs() << "=========================================\n";
        llvm::outs() << "        INSTRUCTION ANALYZER\n";
        llvm::outs() << "=========================================\n\n";

        for (const auto& function : module)
        {
            printFunction(function);
        }
    }

    void InstructionAnalyzer::printFunction(const ::llvm::Function& function) const{

        llvm::outs()<< "--------------------------------------------------\n";
        llvm::outs()<< "Function : "<< function.getName()<< "\n";
        llvm::outs()<< "--------------------------------------------------\n\n";

        for (const auto& basicBlock : function){
            printBasicBlock(basicBlock);
        }
        llvm::outs() << "\n";
    }

    void InstructionAnalyzer::printBasicBlock(const ::llvm::BasicBlock& basicBlock) const{
        llvm::outs() << "Basic Block : ";
        if (basicBlock.hasName())
            llvm::outs() << basicBlock.getName();
        else
            llvm::outs() << "<unnamed>";

        llvm::outs() << "\n";
        for (const auto& instruction : basicBlock)
        {
            printInstruction(instruction);
        }

        llvm::outs() << "\n";
    }

    void InstructionAnalyzer::printInstruction(const ::llvm::Instruction& instruction) const{
        llvm::outs()<< "    ----------------------------------------\n";
        llvm::outs()<< "    Opcode      : "<< instruction.getOpcodeName()<< "\n";
        llvm::outs()<< "    Operands    : "<< instruction.getNumOperands()<< "\n";
        llvm::outs()<< "    Type        : ";

        instruction.getType()->print(llvm::outs());

        llvm::outs() << "\n";

        for (unsigned i = 0; i < instruction.getNumOperands(); ++i)
        {
            printOperand(instruction.getOperand(i), i);
        }
            
        llvm::outs() << "\n";
    }

    void InstructionAnalyzer::printOperand(const ::llvm::Value* value,unsigned index) const{
        llvm::outs()<< "        Operand ["<< index<< "]\n";
        llvm::outs()<< "            Name : ";

        if (value->hasName())
            llvm::outs() << value->getName();
        else
            value->printAsOperand(llvm::outs(), false);

        llvm::outs() << "\n";
        llvm::outs()<< "            Kind : ";

        if (llvm::isa<llvm::Instruction>(value))
            llvm::outs() << "Instruction";

        else if (llvm::isa<llvm::Argument>(value))
            llvm::outs() << "Argument";

        else if (llvm::isa<llvm::Constant>(value))
            llvm::outs() << "Constant";

        else
            llvm::outs() << "Other";

        llvm::outs() << "\n";

        llvm::outs()<< "            Type : ";

        value->getType()->print(llvm::outs());
        llvm::outs() << "\n";
    }

} // namespace atlas::analysis