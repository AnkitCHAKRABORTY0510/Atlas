#pragma once

#include <memory>
#include <string>

#include <llvm/IR/Module.h>
#include <llvm/IR/LLVMContext.h>

namespace atlas::ir{

class IRLoader{
    public:
        IRLoader() = default;

        std::unique_ptr<::llvm::Module>
        load(const std::string& filePath,::llvm::LLVMContext& context);
    };

} // namespace atlas::llvm


/*
std::unique_ptr → because load() returns ownership of a Module.
std::string → because the input is a file path.
llvm::Module → because it's the return type.
llvm::LLVMContext → because the caller provides the context.

Notice what we didn't include:

IRReader.h
SourceMgr.h
raw_ostream.h

Those belong in the implementation (IRLoader.cpp), not the header. This keeps compile times lower and avoids exposing unnecessary LLVM headers to users of IRLoader.
*/