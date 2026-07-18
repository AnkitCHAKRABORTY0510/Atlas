#include "atlas/graph/TraversalPrinter.hpp"

#include <iostream>

namespace atlas::graph
{

void TraversalPrinter::print(
    const std::string& title,
    const std::vector<std::size_t>& traversal) const
{
    std::cout << title << " : ";

    if (traversal.empty())
    {
        std::cout << "None";
    }
    else
    {
        for (std::size_t nodeID : traversal)
        {
            std::cout << "BB" << nodeID << " ";
        }
    }

    std::cout << '\n';
}

} // namespace atlas::graph