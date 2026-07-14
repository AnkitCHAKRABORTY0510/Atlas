#pragma once

#include <llvm/IR/Module.h>

namespace atlas::analysis{

class ModuleAnalyzer{
    public:
        void analyze(const ::llvm::Module& module); //const- we dont want to modify module.. and & because module is big we don't want to copy it
    private:
        void printHeader() const;
        void printModuleInfo(const ::llvm::Module& module) const;
        void printFunctions(const ::llvm::Module& module) const;
        void printBasicBlocks(const ::llvm::Function& function) const;
        void printFooter() const;

};

} // namespace atlas::analysis