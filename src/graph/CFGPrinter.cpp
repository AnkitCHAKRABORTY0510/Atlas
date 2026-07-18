#include "atlas/graph/CFGPrinter.hpp"

#include <iostream>

namespace atlas::graph {

void CFGPrinter::print(const ControlFlowGraph &graph) const {
  std::cout << "\n========== Control Flow Graph ==========\n\n";

  for (std::size_t i = 0; i < graph.size(); ++i) {
    const auto &node = graph.getNode(i);

    std::cout << "BB" << node.id << '\n';

    std::cout << "  Successors : ";

    if (node.successors.empty()) {
      std::cout << "None";
    } else {
      for (auto successor : node.successors) {
        std::cout << "BB" << successor << " ";
      }
    }

    std::cout << '\n';

    std::cout << "  Predecessors : ";

    if (node.predecessors.empty()) {
      std::cout << "None";
    } else {
      for (auto predecessor : node.predecessors) {
        std::cout << "BB" << predecessor << " ";
      }
    }

    std::cout << "\n\n";
  }
}

} // namespace atlas::graph