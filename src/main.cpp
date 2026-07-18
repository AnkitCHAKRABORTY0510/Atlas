#include "atlas/analysis/CFGBuilder.hpp"
#include "atlas/analysis/DefUseAnalyzer.hpp"
#include "atlas/analysis/InstructionAnalyzer.hpp"
#include "atlas/analysis/ModuleAnalyzer.hpp"
#include "atlas/graph/CFGPrinter.hpp"
#include "atlas/ir/IRLoader.hpp"
#include "atlas/algorithms/GraphTraversal.hpp"
#include "atlas/graph/TraversalPrinter.hpp"


#include <iostream>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>

int main() {
  std::cout << "Atlas-Static Analysis Platform\n";
  // llvm::outs() << "Hello from LLVM---LLVM--working!\n";

  llvm::SMDiagnostic error;
  llvm::LLVMContext context;
  atlas::ir::IRLoader loader;
  atlas::analysis::ModuleAnalyzer analyzer;                 // load the module
  atlas::analysis::InstructionAnalyzer instructionAnalyzer; // load the module
  atlas::analysis::DefUseAnalyzer defUseAnalyzer;
  atlas::analysis::CFGBuilder cfgBuilder;
  // loading .ll file
  auto module = loader.load("../test_programs/while-loop.ll", context);

  analyzer.analyze(*module); // call analyzer
  instructionAnalyzer.analyze(*module);
  defUseAnalyzer.analyze(*module);
  atlas::graph::CFGPrinter printer;

  for (const auto &function : *module) {
        if (function.isDeclaration())
        continue;

        auto graph = cfgBuilder.build(function);
        std::cout << "\nFunction: " << function.getName().str() << '\n';
       atlas::graph::TraversalPrinter traversalPrinter;
atlas::algorithms::GraphTraversal traversal;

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

        std::cout << '\n';
    }
  return 0;
}