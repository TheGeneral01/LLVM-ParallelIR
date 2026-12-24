/* =================================================================================  /
    Module: verification.cpp

    Author: TheGeneral01
    Last Updated: 12/24/26

    Description: Verifies the readout matches a provided JSON from the program.
        Tests the following:

         - JSON Reading (passes a known JSON setup into the extension.)
         - IR Reading/Pass (verifies it can look over basic IR.)

/  ================================================================================= */

#include "../passFlags.hpp"
#include <cstdlib>
#include <iostream>
#include <functional>

bool JSONReading() {
    compilationArguments testStruct;
    if (*(parseConfigFile("verifications/testConfig.json")) == testStruct) return true;
    return false;
}

struct verifier {
    uint8_t count = 1;
    uint8_t passed = 0;
    void test(std::function<bool()> funct) {
        if (funct()) passed += 1;
    }

    void testAll() {
        test(JSONReading);
    }
};

int main() {
    verifier verify;
    verify.testAll();
    std::cout << "Passed " << static_cast<int>(verify.passed) << " of " << static_cast<int>(verify.count) << "\n";
    return 0;
}