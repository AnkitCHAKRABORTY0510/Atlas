#pragma once

#include "atlas/graph/ControlFlowGraph.hpp"

namespace atlas::graph{
    class CFGPrinter{
    public:
        void print(const ControlFlowGraph& graph) const;
    };

}