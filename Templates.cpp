#include <iostream>

// A template lets ONE function work for multiple types automatically.
template <typename T>
T square(T n) {
    return n * n;
}

template <typename T>
T findMax(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    std::cout << "square(5) = " << square(5) << std::endl;         // T becomes int
    std::cout << "square(2.5) = " << square(2.5) << std::endl;     // T becomes double

    std::cout << "findMax(3, 7) = " << findMax(3, 7) << std::endl;
    std::cout << "findMax(2.1, 1.9) = " << findMax(2.1, 1.9) << std::endl;

    return 0;
}