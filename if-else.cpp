#include <iostream>

int main() {
    int age = 20;

    if (age > 18) {
        std::cout << "Adult" << std::endl;
    } else if (age == 18) {
        std::cout << "Just turned adult" << std::endl;
    } else {
        std::cout << "Minor" << std::endl;
    }

    return 0;
}
