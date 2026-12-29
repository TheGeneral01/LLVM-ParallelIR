/* =================================================================================  /
    Module: readTree.hpp

    Author: TheGeneral01
    Last Updated: 12/20/26

    Description: Designed with consideration to the current arguments to deduce
        what immediate possible improvements could be made.

/  ================================================================================= */


#pragma once
#include "llvm/IR/PassManager.h"
#include "llvm/IR/Module.h"
#include "llvm/Analysis/LoopInfo.h"

struct PIRPass : llvm::PassInfoMixin<PIRPass> {
    llvm::PreservedAnalyses run(llvm::Module &M, llvm::ModuleAnalysisManager &MAM);
};

struct InspectLoopsPass : public llvm::PassInfoMixin<InspectLoopsPass> {
    llvm::PreservedAnalyses run(llvm::Function &F, llvm::FunctionAnalysisManager &AM);
};