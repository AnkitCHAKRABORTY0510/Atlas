#pragma once

#include <vector>
#include "atlas/analysis/DominatorAnalysis.hpp"
namespace atlas::analysis
{

    struct DominatorTree
    {
        /**
        * children[parent] contains all nodes
        * immediately dominated by parent.
        */
        std::vector<std::vector<std::size_t>> children;
    };

    class DominatorTreeBuilder
    {
    public:

        DominatorTree build(
            const DominatorResult& result) const;
    };

}