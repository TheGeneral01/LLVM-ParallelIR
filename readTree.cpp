#include "readTree.hpp"
#include "llvm/IR/Function.h"
#include "llvm/Support/raw_ostream.h"

llvm::PreservedAnalyses PIRPass::run(llvm::Module &M, llvm::ModuleAnalysisManager &MAM) {
    auto &FAM = MAM.getResult<llvm::FunctionAnalysisManagerModuleProxy>(M).getManager();
    for (llvm::Function &F : M)
        if (!F.isDeclaration())
            InspectLoopsPass().run(F, FAM);
    return llvm::PreservedAnalyses::all();
}

llvm::PreservedAnalyses InspectLoopsPass::run(llvm::Function &F, llvm::FunctionAnalysisManager &FM) {
    // Retrieve LoopInfo for the current function
    llvm::LoopInfo &LI = FM.getResult<llvm::LoopAnalysis>(F);

    // Iterate over top-level loops in the function
    for (llvm::Loop *L : LI) {
        llvm::errs() << "Found loop in function: " << F.getName() << "\n";
        llvm::errs() << "  Header block: " << L->getHeader()->getName() << "\n";
        llvm::errs() << "  Loop depth: " << L->getLoopDepth() << "\n";

        // Check for nested sub-loops
        for (llvm::Loop *SubLoop : L->getSubLoops()) {
          llvm::errs() << "  Nested loop header: " << SubLoop->getHeader()->getName() << "\n";
        }
    }

    return llvm::PreservedAnalyses::all();
}