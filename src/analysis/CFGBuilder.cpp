#include "atlas/analysis/CFGBuilder.hpp"
#include <llvm/IR/CFG.h>

namespace atlas::analysis {

atlas::graph::ControlFlowGraph
CFGBuilder::build(const llvm::Function &function) {
  // Reset and assign a unique ID to every BasicBlock.
  assignBasicBlockIDs(function);

  atlas::graph::ControlFlowGraph graph;

  //----------------------------------------------------------------------
  // Phase 1: Create graph nodes.
  //----------------------------------------------------------------------
  for (const auto &basicBlock : function) {
    atlas::graph::CFGNode node;

    const auto nodeID = basicBlockIDs.at(&basicBlock);

    node.id = nodeID;
    node.basicBlock = &basicBlock;

    graph.addNode(node);
  }

  //----------------------------------------------------------------------
  // Phase 2: Connect successor edges.
  //----------------------------------------------------------------------
  for (const auto &basicBlock : function) {
    const auto nodeID = basicBlockIDs.at(&basicBlock);
    auto &node = graph.getNode(nodeID);

    for (const llvm::BasicBlock *successor : llvm::successors(&basicBlock)) {
      const auto successorID = basicBlockIDs.at(successor);
      node.successors.push_back(successorID);
    }
  }

  //----------------------------------------------------------------------
  // Phase 3: Connect predecessor edges.
  //----------------------------------------------------------------------
  for (const auto &basicBlock : function) {
    const auto nodeID = basicBlockIDs.at(&basicBlock);

    auto &node = graph.getNode(nodeID);

    for (const llvm::BasicBlock *predecessor :
         llvm::predecessors(&basicBlock)) {
      const auto predecessorID = basicBlockIDs.at(predecessor);

      node.predecessors.push_back(predecessorID);
    }
  }

  return graph;
}

void CFGBuilder::assignBasicBlockIDs(const llvm::Function &function) {
  basicBlockIDs.clear();

  std::size_t id = 0;

  for (const auto &basicBlock : function) {
    basicBlockIDs.emplace(&basicBlock, id++);
  }
}

} // namespace atlas::analysis