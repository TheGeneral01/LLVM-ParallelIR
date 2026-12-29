#include <iostream>
#include <random>
#include <vector>

// Simple get and print. Can be parallel but must manage the generator using instanced support.
// Generating random can be parallel, but we need to create separate instances of the same thing in order to do so.

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());

    // Set range
    std::uniform_int_distribution<int> dist(1, 100);

    int len = 100;
    // Fill list
    std::vector<int> numbers;
    numbers.reserve(len);

    for (int i = 0; i < len; ++i) {
        numbers.push_back(dist(gen));
    }
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << '\n';

    return 0;
}