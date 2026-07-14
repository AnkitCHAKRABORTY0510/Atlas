#include "atlas/ir/IRLoader.hpp"

#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>

namespace atlas::ir
{
    //load function to load module and return that module
    std::unique_ptr<::llvm::Module> IRLoader::load(const std::string& filePath, ::llvm::LLVMContext& context)
    {
        llvm::SMDiagnostic error;
        auto module = llvm::parseIRFile(filePath, error, context);
        if (!module)
        {
            error.print("Atlas", llvm::errs());
            return nullptr;
        }
        
        llvm::outs() << "Successfully loaded LLVM IR!\n";
        // llvm::outs() << "Module Name: " << module->getName() << "\n";
        
        return module;
    }
} // namespace atlas::ir