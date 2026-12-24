/* =================================================================================  /
    Module: passFlagManagement.hpp

    Author: TheGeneral01
    Last Updated: 12/22/26

    Description: Holds the pass info for setting up the pass, doesn't actually
        hold the main pass logic.

/  ================================================================================= */

#pragma once
#include <cstdlib>
#include <string>
#include <iostream>

#include "irParser.hpp"

#include "llvm/Support/JSON.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/Support/raw_ostream.h"

#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"

const static std::string configFilename = "PIRConfig.json";

// Will remove later.
inline void print(std::string text) {
    std::cout << text.c_str() << "\n" << std::flush;
};

struct restructureLimitsArgs {
    bool enable = true;
    bool ignoreOrder = false; // Preserves the order of computation.
    int8_t depth = 2; // If = -1, then will check across the entire program. If 0, then disabled. Max of 127.
    bool operator==(const restructureLimitsArgs&) const = default;
};

struct compilationArguments {
    std::string codeFileName = "N/A"; // Relative to current directory.
    bool ignorePrecision = false;
    restructureLimitsArgs restructLimits;
    bool operator==(const compilationArguments&) const = default;
};

/**
 * @brief Parses the config file into its appropriate structs.
 * @param configFile The provided path to the config file.
 * @returns True if able to be parsed, false if unable, throws error with LLVM::error;
 */
llvm::Expected<compilationArguments> parseConfigFile(std::string filepath);

//struct PIRPass : llvm::PassInfoMixin<PIRPass> {
//    llvm::PreservedAnalyses run(llvm::Function &F, llvm::FunctionAnalysisManager &) {
//        
//    };
//};

// Main inline for linking the pass.
extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo llvmGetPassPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION,
        "LLVM-ParallelIR",
        LLVM_VERSION_STRING,
        [](llvm::PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
            [](llvm::StringRef Name, llvm::ModulePassManager &MPM,
            llvm::ArrayRef<llvm::PassBuilder::PipelineElement>) {
                if (Name == "parallel-ir") {
                    return true;
                }
                return false;
            });
        }
    };
}

