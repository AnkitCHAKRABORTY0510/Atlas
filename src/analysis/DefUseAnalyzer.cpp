#include "atlas/analysis/DefUseAnalyzer.hpp"
#include <llvm/Support/raw_ostream.h>

namespace atlas::analysis{

    void DefUseAnalyzer::analyze(const ::llvm::Module& module){
        llvm::outs() << "\n";
        llvm::outs() << "=========================================\n";
        llvm::outs() << "          DEF-USE ANALYZER\n";
        llvm::outs() << "=========================================\n\n";

        for (const auto& function : module){
            analyzeFunction(function);
        }
    }

    void DefUseAnalyzer::analyzeFunction(const ::llvm::Function& function) const{
        llvm::outs()<< "Function : "<< function.getName()<< "\n";
        for (const auto& basicBlock : function){
            analyzeBasicBlock(basicBlock);
        }
        llvm::outs() << "\n";
    }

    void DefUseAnalyzer::analyzeBasicBlock(const ::llvm::BasicBlock& basicBlock) const{
        for (const auto& instruction : basicBlock){
            analyzeInstruction(instruction);
        }
    }

    void DefUseAnalyzer::analyzeInstruction(const ::llvm::Instruction& instruction) const{
        //Ignore Instructions That Don't Define Values like store, ret, br, switch
        if (instruction.getType()->isVoidTy())
            return;

        llvm::outs()<< "Instruction : ";
        instruction.print(llvm::outs());
        llvm::outs() << "\n";
        
        //print the defined value
        llvm::outs() << "Defines : ";
        if (instruction.hasName())
            llvm::outs() << instruction.getName();
        else
            instruction.printAsOperand(llvm::outs(), false);



        llvm::outs() << "\n";
        llvm::outs()<< "Users : "<< instruction.getNumUses()<< "\n";

        for (const auto* user : instruction.users()){
            printUser(user);
        }

        llvm::outs() << "\n";
    }

    void DefUseAnalyzer::printUser(const ::llvm::User* user) const{
        llvm::outs() << "    -> ";
        if (const auto* instruction =llvm::dyn_cast<llvm::Instruction>(user)){
            instruction->print(llvm::outs());
        }
        else{
            llvm::outs() << "<Non-Instruction User>";//printing full user instruction
        }
        llvm::outs() << "\n";
    }

    

}