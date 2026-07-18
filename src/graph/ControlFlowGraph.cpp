#include "atlas/graph/ControlFlowGraph.hpp"

namespace atlas::graph{

    void ControlFlowGraph::addNode(const CFGNode& node){
        nodes.push_back(node);
    }

    CFGNode & ControlFlowGraph::getNode(std::size_t id){
        return nodes.at(id);
    }
    const CFGNode & ControlFlowGraph::getNode(std::size_t id) const{
        return nodes.at(id);
    }

    std::size_t ControlFlowGraph::size() const{
        return nodes.size();
    }

}