#pragma once
#include <cstdlib>

struct restructureLimitsArgs {
    bool enable = true;
    bool ignoreOrder = false; // Preserves the order of computation.
    int8_t depth = 4; // If <= -1, then will check across the entire program. If 0, then disabled.
};

struct compilationArguments {
    bool ignorePrecision = false;
    restructureLimitsArgs restructLimits;
};