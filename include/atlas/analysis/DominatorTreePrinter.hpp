#pragma once

#include "atlas/analysis/DominatorTree.hpp"

namespace atlas::analysis
{

class DominatorTreePrinter
{
public:
    void print(const DominatorTree& tree) const;
};

}