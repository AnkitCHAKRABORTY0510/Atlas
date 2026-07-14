#include "atlas/analysis/ModuleAnalyzer.hpp"
#include <llvm/Support/raw_ostream.h>

namespace atlas::analysis{

    void ModuleAnalyzer::printHeader() const{
        llvm::outs() << "\n";
        llvm::outs() << "=========================================\n";
        llvm::outs() << "            MODULE SUMMARY\n";
        llvm::outs() << "=========================================\n";
    }

    void ModuleAnalyzer::printModuleInfo(const ::llvm::Module& module) const{
        llvm::outs() << "Module Name       : " << module.getName() << "\n";
        llvm::outs() << "Total Functions   : " << module.size() << "\n\n";
    }

    void ModuleAnalyzer::printFunctions(const ::llvm::Module& module) const
    {
        llvm::outs() << "Functions\n";
        llvm::outs() << "-----------------------------------------\n";
        std::size_t functionIndex = 1;

        for (const auto& function : module)
        {
            llvm::outs()<< "\n--------------------------------------------------\n";
            llvm::outs()<< "Function ["<< functionIndex++<< "]\n";
            llvm::outs()<< "--------------------------------------------------\n";
            llvm::outs()<< "Name            : "<< function.getName()<< "\n";
            llvm::outs()<< "Arguments       : "<< function.arg_size()<< "\n";

            llvm::outs()<< "Basic Blocks    : "<< function.size()<< "\n";

            // Basic blocks will be printed here
            printBasicBlocks(function);
        }
    }

    void ModuleAnalyzer::printBasicBlocks(const ::llvm::Function& function) const{
        std::size_t instructionCount = 0;

        for (const auto& basicBlock : function){
            instructionCount += basicBlock.size();
        }

        llvm::outs()<< "Instructions    : "<< instructionCount<< "\n\n";
        std::size_t basicBlockIndex = 1;
        for (const auto& basicBlock : function)
        {
            llvm::outs()<< "    Basic Block ["<< basicBlockIndex++<< "]\n";
            llvm::outs()<< "        Name          : ";

            if (basicBlock.hasName())
                llvm::outs() << basicBlock.getName();
            else
                llvm::outs() << "<unnamed>";

            llvm::outs() << "\n";

            llvm::outs()<< "        Instructions  : "<< basicBlock.size()<< "\n\n";
        }
    }


    void ModuleAnalyzer::analyze(const ::llvm::Module& module)
    {
        printHeader();
        printModuleInfo(module);
        printFunctions(module);
        printFooter();
    }

    void ModuleAnalyzer::printFooter() const
    {
        llvm::outs() << "=========================================\n";
    }

} // namespace atlas::analysis