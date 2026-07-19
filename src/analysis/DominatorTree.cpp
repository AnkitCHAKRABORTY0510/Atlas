#include "atlas/analysis/DominatorTree.hpp"

namespace atlas::analysis
{

DominatorTree DominatorTreeBuilder::build(
    const DominatorResult& result) const
{
    DominatorTree tree;

    tree.children.resize(result.immediateDominators.size());

    for (std::size_t node = 1; node < result.immediateDominators.size(); ++node)
    {
        int parent = result.immediateDominators[node];

        if (parent != -1)
        {
            tree.children[parent].push_back(node);
        }
    }

    return tree;
}

}