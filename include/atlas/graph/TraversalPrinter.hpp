#ifndef ATLAS_GRAPH_TRAVERSAL_PRINTER_HPP
#define ATLAS_GRAPH_TRAVERSAL_PRINTER_HPP

#include <string>
#include <vector>
#include <cstddef>

namespace atlas::graph
{

class TraversalPrinter
{
public:

    /**
     * @brief Prints a graph traversal sequence.
     *
     * Example:
     *
     * DFS Order : BB0 BB1 BB2 BB3
     *
     * @param title Title of the traversal.
     * @param traversal Sequence of visited node IDs.
     */
    void print(
        const std::string& title,
        const std::vector<std::size_t>& traversal) const;
};

} // namespace atlas::graph

#endif