#pragma once

#include <vector>
#include <cstddef>

namespace llvm{
    class BasicBlock;
}

namespace atlas::graph{
    struct CFGNode{
        std::size_t id;
        const llvm::BasicBlock* basicBlock;
        std::vector<std::size_t> successors;
        std::vector<std::size_t> predecessors;
    };

}