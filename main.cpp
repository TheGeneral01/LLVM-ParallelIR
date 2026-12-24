/* =================================================================================  /
    Module: main.cpp

    Author: TheGeneral01
    Last Updated: 12/22/26

    Description: Provides a direct input for LLVM IR, or a link to a .ll file, with
        alternatively a path to a .ll file. Also parses any arguments or references
        to a PIRConfig.json file.

/  ================================================================================= */

#include "passFlags.hpp"

#include <string>
#include <vector>
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc == 1) throw std::runtime_error("LLVM-ParallelIR: error: No input files."); // Will redo later.
    // Cast filenames to strings, must end in .ll or .bc #TODO: Add .bc support later.
    std::vector<std::string> fileNames;
    for (std::size_t i = 0; i < argc; i++) {
        std::string cur = static_cast<std::string>(argv[i]);
        if (cur.ends_with(".ll") || cur.ends_with(".bc")) {
            fileNames.push_back(cur);
        }
        if (cur == configFilename) {
            auto config = parseConfigFile(configFilename);
            print(config->codeFileName);
        }
    }
    for (const auto& file : fileNames) {

    }

    return 0;
}