#include "atlas/analysis/CFGBuilder.hpp"
#include "atlas/analysis/DefUseAnalyzer.hpp"
#include "atlas/analysis/DominatorAnalysis.hpp"
#include "atlas/analysis/DominatorPrinter.hpp"
#include "atlas/analysis/DominatorTree.hpp"
#include "atlas/analysis/DominatorTreePrinter.hpp"
#include "atlas/analysis/InstructionAnalyzer.hpp"
#include "atlas/analysis/ModuleAnalyzer.hpp"
#include "atlas/algorithms/GraphTraversal.hpp"
#include "atlas/graph/CFGPrinter.hpp"
#include "atlas/graph/TraversalPrinter.hpp"
#include "atlas/ir/IRLoader.hpp"


#include <iostream>

#include <llvm/IR/LLVMContext.h>

int main()
{
    std::cout << "Atlas - Static Analysis Platform\n";

    llvm::LLVMContext context;

    atlas::ir::IRLoader loader;

    auto module =
        loader.load("../test_programs/while-loop.ll", context);

    if (!module)
    {
        return 1;
    }

    atlas::analysis::ModuleAnalyzer moduleAnalyzer;
    atlas::analysis::InstructionAnalyzer instructionAnalyzer;
    atlas::analysis::DefUseAnalyzer defUseAnalyzer;
    atlas::analysis::CFGBuilder cfgBuilder;

    moduleAnalyzer.analyze(*module);
    instructionAnalyzer.analyze(*module);
    defUseAnalyzer.analyze(*module);

    atlas::algorithms::GraphTraversal traversal;
    atlas::graph::TraversalPrinter traversalPrinter;

    atlas::analysis::DominatorAnalysis dominatorAnalysis;
    atlas::analysis::DominatorPrinter dominatorPrinter;

    atlas::analysis::DominatorTreeBuilder dominatorTreeBuilder;
    atlas::analysis::DominatorTreePrinter dominatorTreePrinter;

    for (const auto& function : *module)
    {
        if (function.isDeclaration())
        {
            continue;
        }

        std::cout
            << "\n=====================================\n";

        std::cout
            << "Function : "
            << function.getName().str()
            << '\n';

        std::cout
            << "=====================================\n";

        auto graph = cfgBuilder.build(function);

        //--------------------------------------------------------
        // Traversals
        //--------------------------------------------------------

        traversalPrinter.print(
            "DFS Order",
            traversal.depthFirstSearch(graph, 0));

        traversalPrinter.print(
            "Postorder",
            traversal.postorder(graph, 0));

        traversalPrinter.print(
            "Reverse Postorder",
            traversal.reversePostorder(graph, 0));

        traversalPrinter.print(
            "BFS Order",
            traversal.breadthFirstSearch(graph, 0));

        //--------------------------------------------------------
        // Dominator Analysis
        //--------------------------------------------------------

        auto dominatorResult =
            dominatorAnalysis.analyze(graph);

        dominatorPrinter.print(
            dominatorResult);

        std::cout << '\n';

        //--------------------------------------------------------
        // Dominator Tree
        //--------------------------------------------------------

        auto dominatorTree =
            dominatorTreeBuilder.build(dominatorResult);

        dominatorTreePrinter.print(dominatorTree);

        std::cout << '\n';
            }

    return 0;
}