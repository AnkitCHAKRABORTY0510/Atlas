#include "atlas/analysis/DominatorTreePrinter.hpp"

#include <iostream>

namespace atlas::analysis
{

void DominatorTreePrinter::print(
    const DominatorTree& tree) const
{
    std::cout << "\n========== Dominator Tree ==========\n";

    for (std::size_t parent = 0; parent < tree.children.size(); ++parent)
    {
        std::cout << "BB" << parent << " -> ";

        for (std::size_t child : tree.children[parent])
        {
            std::cout << "BB" << child << " ";
        }

        std::cout << '\n';
    }

    std::cout << "====================================\n";
}

}