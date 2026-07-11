#include <iostream>

// A pointer stores a memory ADDRESS, not a value directly.
void resetToZero(int *ptr) {
    if (ptr != nullptr) {      // always check before dereferencing
        *ptr = 0;              // go to the address, set the value there to 0
    }
}

int main() {
    int num = 42;
    int *ptr = &num;   // ptr now holds the address of num

    std::cout << "num = " << num << std::endl;
    std::cout << "Address stored in ptr: " << ptr << std::endl;
    std::cout << "Value at that address (*ptr): " << *ptr << std::endl;

    *ptr = 99;   // change num THROUGH the pointer
    std::cout << "After *ptr = 99, num = " << num << std::endl;

    resetToZero(ptr);
    std::cout << "After resetToZero, num = " << num << std::endl;

    // Demonstrating a safe nullptr check
    int *emptyPtr = nullptr;
    resetToZero(emptyPtr);   // safe - function checks for nullptr, does nothing
    std::cout << "Called resetToZero on nullptr safely, no crash." << std::endl;

    return 0;
}