#include "atlas/analysis/DominatorPrinter.hpp"

#include <iostream>

namespace atlas::analysis
{

void DominatorPrinter::print(
    const DominatorResult& result) const
{
    std::cout << "\n========== Dominator Analysis ==========\n";

    for (std::size_t node = 0;
         node < result.dominatorSets.size();
         ++node)
    {
        std::cout << "Dom(BB" << node << ") = {";

        bool first = true;

        for (std::size_t dominator = 0;
             dominator < result.dominatorSets[node].size();
             ++dominator)
        {
            if (!result.dominatorSets[node][dominator])
            {
                continue;
            }

            if (!first)
            {
                std::cout << ", ";
            }

            std::cout << "BB" << dominator;

            first = false;
        }

        std::cout << "}\n";
    }
    

    std::cout << "\nImmediate Dominators:\n";

    for (std::size_t i = 0; i < result.immediateDominators.size(); ++i)
    {
        if (result.immediateDominators[i] == -1)
        {
            std::cout << "idom(BB" << i << ") = None\n";
        }
        else
        {
            std::cout << "idom(BB" << i << ") = BB"
                    << result.immediateDominators[i]
                    << "\n";
        }
    }


    std::cout << "========================================\n";
}

}