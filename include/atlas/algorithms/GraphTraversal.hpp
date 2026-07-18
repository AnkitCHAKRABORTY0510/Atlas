#pragma once

#include "atlas/graph/ControlFlowGraph.hpp"
#include <vector>

namespace atlas::algorithms {

class GraphTraversal {
public:
  std::vector<std::size_t> depthFirstSearch(const graph::ControlFlowGraph &,std::size_t) const;
  std::vector<std::size_t> preorder(const graph::ControlFlowGraph &,std::size_t) const;
  std::vector<std::size_t> postorder(const graph::ControlFlowGraph &,std::size_t) const;
  std::vector<std::size_t> reversePostorder(const graph::ControlFlowGraph &graph,std::size_t startNode) const;
  std::vector<std::size_t> breadthFirstSearch(const graph::ControlFlowGraph &graph,std::size_t startNode) const;

private:
  void dfs(const graph::ControlFlowGraph &, std::size_t, std::vector<bool> &,std::vector<std::size_t> &) const;
  void postorderDFS(const graph::ControlFlowGraph &, std::size_t,std::vector<bool> &, std::vector<std::size_t> &) const;
};

} // namespace atlas::algorithms