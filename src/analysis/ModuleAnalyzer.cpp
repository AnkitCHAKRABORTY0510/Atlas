#include "atlas/analysis/ModuleAnalyzer.hpp"
#include <llvm/Support/raw_ostream.h>

namespace atlas::analysis{

    void ModuleAnalyzer::analyze(const ::llvm::Module& module)
    {
        llvm::outs() << "\n";
        llvm::outs() << "=========================================\n";
        llvm::outs() << "            MODULE SUMMARY\n";
        llvm::outs() << "=========================================\n";

        llvm::outs() << "Module Name       : " << module.getName() << "\n";
        llvm::outs() << "Total Functions   : " << module.size() << "\n\n";

        llvm::outs() << "Functions\n";
        llvm::outs() << "-----------------------------------------\n";

        std::size_t functionIndex = 1;

        for (const auto &function : module)
        {
            llvm::outs() << "[" << functionIndex++ << "] "<< function.getName() << "\n";
            llvm::outs() << "    Basic Blocks : "<< function.size() << "\n";
            llvm::outs() << "    Arguments    : "<< function.arg_size() << "\n";
            llvm::outs() << "    Instructions : ";

            std::size_t instructionCount = 0;

            for (const auto &basicBlock : function)
            {
                instructionCount += basicBlock.size();
            }

            llvm::outs() << instructionCount << "\n";

            llvm::outs() << "\n";
        }

        llvm::outs() << "=========================================\n";
    }

} // namespace atlas::analysis