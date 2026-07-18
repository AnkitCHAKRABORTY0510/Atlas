#pragma once

#include "atlas/graph/CFGNode.hpp"
#include <vector>

namespace atlas::graph{

class ControlFlowGraph{
    public:
        void addNode(const CFGNode& node);
        CFGNode& getNode(std::size_t id);
        const CFGNode& getNode(std::size_t id) const;
        std::size_t size() const;

    private:
        std::vector<CFGNode> nodes;
    };
}