#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    // Basic lambda - a small, nameless function
    auto add = [](int a, int b) {
        return a + b;
    };
    std::cout << "add(3, 4) = " << add(3, 4) << std::endl;

    // Lambda capturing a variable from outside (by value)
    int threshold = 5;
    auto isAboveThreshold = [threshold](int x) {
        return x > threshold;
    };
    std::cout << "isAboveThreshold(10) = " << isAboveThreshold(10) << std::endl;
    std::cout << "isAboveThreshold(2) = " << isAboveThreshold(2) << std::endl;

    // Real use: passing a lambda into std::sort for custom sorting
    std::vector<int> nums = {5, 2, 8, 1, 9};
    std::sort(nums.begin(), nums.end(), [](int a, int b) {
        return a > b;   // descending order instead of default ascending
    });

    std::cout << "Sorted descending: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    return 0;
}
