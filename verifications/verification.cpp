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

#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct verifyFunct {
    std::string name;
    std::string ifFailMsg;

    verifyFunct(std::string n, std::string failMsg)
        : name(std::move(n)), ifFailMsg(std::move(failMsg)) {}

    virtual ~verifyFunct() = default;
    virtual bool testFunction() const = 0;
};

struct JSONReadTest : verifyFunct {
    JSONReadTest()
        : verifyFunct("JSONReadTest", "Failed to read JSON file!") {}

    bool testFunction() const override {
        compilationArguments testStruct;
        auto parsed = parseConfigFile("verifications/testConfig.json");
        return parsed && (*parsed == testStruct);
    }
};

struct verifier {
    std::size_t passed = 0;
    std::size_t failed = 0;

    void test(const verifyFunct& t) {
        auto runner = [&]() { return t.testFunction(); };
        if (run(runner)) {
            ++passed;
        } else {
            ++failed;
            std::cerr << "[" << t.name << "] " << t.ifFailMsg << "\n";
        }
    }

    bool run(const std::function<bool()>& funct) {
        return funct();
    }

    void testAll(const std::vector<std::unique_ptr<verifyFunct>>& allTests) {
        passed = 0;
        failed = 0;
        for (const auto& t : allTests) {
            if (t) {
                test(*t);
            }
        }
    }
};

int main() {
    std::vector<std::unique_ptr<verifyFunct>> allTests;
    allTests.push_back(std::make_unique<JSONReadTest>());

    verifier v;
    v.testAll(allTests);
    std::cout << "Passed: " << v.passed << ", Failed: " << v.failed << "\n";
}