#include <iostream>

int main() {
    int numbers[5] = {10, 20, 30, 40, 50};
    std::cout << numbers[0] << std::endl;  // prints 10

    for (int i = 0; i < 5; i++) {
        std::cout << numbers[i] << std::endl;
    }

    return 0;
}