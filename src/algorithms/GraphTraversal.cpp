#include "atlas/algorithms/GraphTraversal.hpp"
#include <algorithm>
#include <queue>

namespace atlas::algorithms
{

std::vector<std::size_t>
GraphTraversal::depthFirstSearch(const atlas::graph::ControlFlowGraph& graph,std::size_t startNode) const{
    // Keeps track of whether a node has already been visited.
    std::vector<bool> visited(graph.size(), false);

    // Stores the DFS traversal order.
    std::vector<std::size_t> traversal;

    // Start recursive DFS.
    dfs(graph,startNode,visited,traversal);
    return traversal;
}

void GraphTraversal::dfs(const atlas::graph::ControlFlowGraph& graph,std::size_t nodeID,std::vector<bool>& visited,std::vector<std::size_t>& traversal) const
{
    // Stop if the node has already been visited.
    if (visited[nodeID]){
        return;
    }

    // Mark the current node as visited.
    visited[nodeID] = true;

    // Record the visit.
    traversal.push_back(nodeID);

    // Retrieve the current CFG node.
    const auto& node = graph.getNode(nodeID);

    // Visit all successor nodes.
    for (std::size_t successor : node.successors)
    {
        dfs(graph,successor,visited,traversal);
    }
}

std::vector<std::size_t>GraphTraversal::preorder(const graph::ControlFlowGraph& graph,std::size_t startNode) const{
    return depthFirstSearch(graph, startNode);
}

std::vector<std::size_t>GraphTraversal::postorder(const graph::ControlFlowGraph& graph,std::size_t startNode) const{
    std::vector<bool> visited(graph.size(), false);
    std::vector<std::size_t> traversal;

    postorderDFS(graph,startNode,visited,traversal);

    return traversal;
}

void GraphTraversal::postorderDFS(
    const graph::ControlFlowGraph& graph,
    std::size_t nodeID,
    std::vector<bool>& visited,
    std::vector<std::size_t>& traversal) const
{
    // If already visited, stop.
    if (visited[nodeID])
    {
        return;
    }

    // Mark the current node as visited.
    visited[nodeID] = true;

    // Get the current CFG node.
    const auto& node = graph.getNode(nodeID);

    // Visit all successors first.
    for (std::size_t successor : node.successors)
    {
        postorderDFS(
            graph,
            successor,
            visited,
            traversal);
    }

    // Record the node after all successors are processed.
    traversal.push_back(nodeID);
}

    std::vector<std::size_t>GraphTraversal::reversePostorder(const graph::ControlFlowGraph& graph,std::size_t startNode) const{
        auto traversal = postorder(graph, startNode);
        std::reverse(traversal.begin(), traversal.end());
        return traversal;
    }

    

std::vector<std::size_t>GraphTraversal::breadthFirstSearch(const graph::ControlFlowGraph& graph, std::size_t startNode) const{
    std::vector<std::size_t> traversal;
    std::vector<bool> visited(graph.size(), false);
    std::queue<std::size_t> workQueue;
    visited[startNode] = true;
    workQueue.push(startNode);

    while (!workQueue.empty()){
        std::size_t currentNode = workQueue.front();
        workQueue.pop();

        traversal.push_back(currentNode);

        const auto& node = graph.getNode(currentNode);

        for (std::size_t successor : node.successors)
        {
            if (!visited[successor])
            {
                visited[successor] = true;
                workQueue.push(successor);
            }
        }
    }

    return traversal;
}


} // namespace atlas::algorithms