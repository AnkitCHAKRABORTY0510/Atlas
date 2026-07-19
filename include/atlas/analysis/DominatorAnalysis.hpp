#ifndef ATLAS_ANALYSIS_DOMINATOR_ANALYSIS_HPP
#define ATLAS_ANALYSIS_DOMINATOR_ANALYSIS_HPP

#include "atlas/core/BitVector.hpp"
#include "atlas/graph/ControlFlowGraph.hpp"

#include <cstddef>
#include <vector>

namespace atlas::analysis
{

/**
 * @brief Stores the result of the Dominator Analysis.
 *
 * dominatorSets[i][j] == true
 * means node j dominates node i.
 *
 * Example:
 *
 * Dom(BB2) = {BB0, BB1, BB2}
 *
 * is represented as
 *
 * dominatorSets[2] =
 * { true, true, true, false }
 */
struct DominatorResult
{
    /**
     * Dominator set for each basic block.
     *
     * dominatorSets[i][j] == true
     * means BBj dominates BBi.
     */
    std::vector<atlas::core::BitVector> dominatorSets;

    /**
     * Immediate Dominator.
     *
     * immediateDominators[i] stores the parent of
     * node i in the Dominator Tree.
     *
     * Entry node = -1.
     */
    std::vector<int> immediateDominators;
};

/**
 * @brief Classical iterative Dominator Analysis.
 *
 * Computes the dominator set for every basic block in a
 * Control Flow Graph.
 *
 * Algorithm:
 *
 * Dom(entry) = {entry}
 * Dom(n)     = All Nodes
 *
 * repeat
 *      Dom(n) =
 *          {n} U Intersection(Dom(pred))
 * until no changes
 *
 * Complexity:
 *
 * Time  : O(V * E)
 * Space : O(V²)
 *
 * Suitable for educational and research purposes.
 * Can later be replaced by the Lengauer-Tarjan algorithm
 * without changing the public API.
 */
class DominatorAnalysis
{
public:
    DominatorResult analyze(
        const atlas::graph::ControlFlowGraph& graph,
        std::size_t entryNode = 0) const;

private:

    /**
     * @brief Computes the intersection of two dominator sets.
     */
    atlas::core::BitVector intersect(
        const atlas::core::BitVector& lhs,
        const atlas::core::BitVector& rhs) const;

    void computeImmediateDominators(
        DominatorResult& result) const;
};

} // namespace atlas::analysis

#endif