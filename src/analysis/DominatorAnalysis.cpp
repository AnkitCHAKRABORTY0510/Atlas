#include "atlas/analysis/DominatorAnalysis.hpp"
#include <algorithm>

namespace atlas::analysis
{

atlas::core::BitVector  DominatorAnalysis::intersect(const atlas::core::BitVector & lhs,const atlas::core::BitVector & rhs) const{
    atlas::core::BitVector  result(lhs.size(), false);

    for (std::size_t i = 0; i < lhs.size(); ++i)
    {
        result[i] = lhs[i] && rhs[i];
    }

    return result;
}

void DominatorAnalysis::computeImmediateDominators(DominatorResult& result) const{
    result.immediateDominators.assign(result.dominatorSets.size(),-1);
    const std::size_t nodeCount = result.dominatorSets.size();
    
    for (std::size_t node = 1; node < nodeCount; ++node){
        const auto& dominators = result.dominatorSets[node];
        
        for (std::size_t candidate = 0; candidate < nodeCount; ++candidate){
            if (!dominators[candidate] || candidate == node)
            {
                continue;
            }

            bool isImmediate = true;

            for (std::size_t other = 0; other < nodeCount; ++other)
            {
                if (other == candidate || other == node)
                {
                    continue;
                }

                if (!dominators[other])
                {
                    continue;
                }

                if (result.dominatorSets[other][candidate])
                {
                    isImmediate = false;
                    break;
                }
            }

            if (isImmediate)
            {
                result.immediateDominators[node] = static_cast<int>(candidate);
                break;
            }
        }
    }
}

DominatorResult DominatorAnalysis::analyze(const atlas::graph::ControlFlowGraph& graph,std::size_t entryNode) const{
    DominatorResult result;

    const std::size_t nodeCount = graph.size();

    if (nodeCount == 0){
        return result;
    }

    //----------------------------------------------------------------------
    // Initialization
    //----------------------------------------------------------------------

    result.dominatorSets.resize(
        nodeCount,
        atlas::core::BitVector (nodeCount, true));

    // Entry node dominates only itself.
    std::fill(
        result.dominatorSets[entryNode].begin(),
        result.dominatorSets[entryNode].end(),
        false);

    result.dominatorSets[entryNode][entryNode] = true;

    //----------------------------------------------------------------------
    // Fixed Point Iteration
    //----------------------------------------------------------------------

    bool changed = true;

    while (changed){
        changed = false;

        for (std::size_t nodeID = 0; nodeID < nodeCount; ++nodeID)
        {
            if (nodeID == entryNode)
            {
                continue;
            }

            const auto& node = graph.getNode(nodeID);

            //------------------------------------------------------------------
            // Start with universal set.
            //------------------------------------------------------------------

            atlas::core::BitVector  newDominators(
                nodeCount,
                true);

            //------------------------------------------------------------------
            // Intersect all predecessor dominator sets.
            //------------------------------------------------------------------

            for (auto predecessor : node.predecessors)
            {
                newDominators = intersect(
                    newDominators,
                    result.dominatorSets[predecessor]);
            }

            //------------------------------------------------------------------
            // Every node dominates itself.
            //------------------------------------------------------------------

            newDominators[nodeID] = true;

            //------------------------------------------------------------------
            // Update if changed.
            //------------------------------------------------------------------

            if (newDominators != result.dominatorSets[nodeID])
            {
                result.dominatorSets[nodeID] =
                    std::move(newDominators);

                changed = true;
            }
        }
    }

    computeImmediateDominators(result);
    return result;
}

}