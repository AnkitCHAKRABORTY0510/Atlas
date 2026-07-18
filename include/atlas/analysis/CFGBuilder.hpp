#pragma once

#include "atlas/graph/ControlFlowGraph.hpp"
#include <llvm/IR/Function.h>
#include <unordered_map>

namespace llvm{
    class BasicBlock;
}

namespace atlas::analysis{

class CFGBuilder{
    public:
        atlas::graph::ControlFlowGraph
        build(const llvm::Function& function);

    private:

        void assignBasicBlockIDs(
            const llvm::Function& function);

        std::unordered_map<
            const llvm::BasicBlock*,
            std::size_t> basicBlockIDs;
    };

}