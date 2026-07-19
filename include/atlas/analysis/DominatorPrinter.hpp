#ifndef ATLAS_ANALYSIS_DOMINATOR_PRINTER_HPP
#define ATLAS_ANALYSIS_DOMINATOR_PRINTER_HPP

#include "atlas/analysis/DominatorAnalysis.hpp"

namespace atlas::analysis{
    /**
    * @brief Prints the Dominator Analysis result.
    *
    * Example:
    *
    * Dom(BB0) = {BB0}
    *
    * Dom(BB1) = {BB0, BB1}
    *
    * Dom(BB2) = {BB0, BB1, BB2}
    */
    class DominatorPrinter
    {
    public:

        /**
        * @brief Print all dominator sets.
        *
        * @param result Dominator analysis result.
        */
        void print(
            const DominatorResult& result) const;
    };

}

#endif