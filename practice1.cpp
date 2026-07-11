#include <iostream>

int sum(int arr[], int size) {
    int total = 0;
    for (int i = 0; i < size; i++) {
        total = total + arr[i];
    }
    return total;
}

int main() {
    int numbers[5] = {10, 20, 30, 40, 50};

    for (int i = 0; i < 5; i++) {
        std::cout << numbers[i] << std::endl;
    }

    int total = sum(numbers, 5);

    if (total > 100) {
        std::cout << "Big sum!" << std::endl;
    } else {
        std::cout << "Small sum" << std::endl;
    }

    std::cout << total << std::endl;

    return 0;
}