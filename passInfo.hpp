#pragma once
#include <cstdlib>
#include <string>
#include <iostream>

#include "llvm/Support/JSON.h"
#include "llvm/Support/MemoryBuffer.h"
#include "llvm/Support/raw_ostream.h"

const static std::string configFilename = "PIRConfig.json";

inline void print(std::string text) {
    std::cout << text.c_str() << "\n" << std::flush;
};

struct restructureLimitsArgs {
    bool enable = true;
    bool ignoreOrder = false; // Preserves the order of computation.
    int8_t depth = 4; // If = -1, then will check across the entire program. If 0, then disabled. Max of 127.
};

struct compilationArguments {
    std::string codeFileName = "N/A"; // Relative to current directory.
    bool ignorePrecision = false;
    restructureLimitsArgs restructLimits;
};

/**
 * @brief Parses the config file into its appropriate structs.
 * @param configFile The provided path to the config file.
 * @returns True if able to be parsed, false if unable, throws error with LLVM::error;
 */
llvm::Expected<compilationArguments> parseConfigFile(std::string filepath);