#pragma once

#include <llvm/IR/Module.h>

namespace atlas::analysis{

class ModuleAnalyzer{
    public:
        void analyze(const ::llvm::Module& module); //const- we dont want to modify module.. and & because module is big we don't want to copy it

};

} // namespace atlas::analysis