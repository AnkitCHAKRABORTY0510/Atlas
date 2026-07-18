#include "atlas/analysis/InstructionAnalyzer.hpp"
#include <llvm/Support/raw_ostream.h>
#include <llvm/IR/Value.h>
#include <llvm/IR/Argument.h>
#include <llvm/IR/Constant.h>
#include <llvm/IR/Instructions.h>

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
        
        printInstructionClass(instruction);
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

    void InstructionAnalyzer::printInstructionClass(const llvm::Instruction& instruction) const{
        llvm::outs() << "    LLVM Class  : ";

        if (llvm::isa<llvm::AllocaInst>(instruction))
        {
            llvm::outs() << "AllocaInst";
        }
        else if (llvm::isa<llvm::LoadInst>(instruction))
        {
            llvm::outs() << "LoadInst";
        }
        else if (llvm::isa<llvm::StoreInst>(instruction))
        {
            llvm::outs() << "StoreInst";
        }

        // Arithmetic
        else if (llvm::isa<llvm::BinaryOperator>(instruction))
        {
            llvm::outs() << "BinaryOperator";
        }
        else if (llvm::isa<llvm::UnaryOperator>(instruction))
        {
            llvm::outs() << "UnaryOperator";
        }

        // Comparisons
        else if (llvm::isa<llvm::ICmpInst>(instruction))
        {
            llvm::outs() << "ICmpInst";
        }
        else if (llvm::isa<llvm::FCmpInst>(instruction))
        {
            llvm::outs() << "FCmpInst";
        }

        // Control Flow
        else if (llvm::isa<llvm::BranchInst>(instruction))
        {
            llvm::outs() << "BranchInst";
        }
        else if (llvm::isa<llvm::SwitchInst>(instruction))
        {
            llvm::outs() << "SwitchInst";
        }
        else if (llvm::isa<llvm::ReturnInst>(instruction))
        {
            llvm::outs() << "ReturnInst";
        }
        else if (llvm::isa<llvm::IndirectBrInst>(instruction))
        {
            llvm::outs() << "IndirectBrInst";
        }

        // Calls
        else if (llvm::isa<llvm::CallInst>(instruction))
        {
            llvm::outs() << "CallInst";
        }
        else if (llvm::isa<llvm::InvokeInst>(instruction))
        {
            llvm::outs() << "InvokeInst";
        }
        else if (llvm::isa<llvm::CallBrInst>(instruction))
        {
            llvm::outs() << "CallBrInst";
        }

        // Memory
        else if (llvm::isa<llvm::GetElementPtrInst>(instruction))
        {
            llvm::outs() << "GetElementPtrInst";
        }
        else if (llvm::isa<llvm::PHINode>(instruction))
        {
            llvm::outs() << "PHINode";
        }
        else if (llvm::isa<llvm::SelectInst>(instruction))
        {
            llvm::outs() << "SelectInst";
        }

        // Casts
        else if (llvm::isa<llvm::CastInst>(instruction))
        {
            llvm::outs() << "CastInst";
        }

        // Exception Handling
        else if (llvm::isa<llvm::LandingPadInst>(instruction))
        {
            llvm::outs() << "LandingPadInst";
        }
        else if (llvm::isa<llvm::ResumeInst>(instruction))
        {
            llvm::outs() << "ResumeInst";
        }

        // Atomics
        else if (llvm::isa<llvm::AtomicCmpXchgInst>(instruction))
        {
            llvm::outs() << "AtomicCmpXchgInst";
        }
        else if (llvm::isa<llvm::AtomicRMWInst>(instruction))
        {
            llvm::outs() << "AtomicRMWInst";
        }
        else if (llvm::isa<llvm::FenceInst>(instruction))
        {
            llvm::outs() << "FenceInst";
        }

        // Vector
        else if (llvm::isa<llvm::ShuffleVectorInst>(instruction))
        {
            llvm::outs() << "ShuffleVectorInst";
        }
        else if (llvm::isa<llvm::ExtractElementInst>(instruction))
        {
            llvm::outs() << "ExtractElementInst";
        }
        else if (llvm::isa<llvm::InsertElementInst>(instruction))
        {
            llvm::outs() << "InsertElementInst";
        }

        else
        {
            llvm::outs() << "Unknown";
        }

        llvm::outs() << "\n";
    }

} // namespace atlas::analysis