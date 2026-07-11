#include <iostream>

// A reference is another name for an existing variable - same memory, no copy.
void addTen(int &x) {
    x = x + 10;   // modifies the ORIGINAL variable directly
}

int main() {
    int num = 5;
    int &ref = num;   // ref is now just another label for num's memory

    std::cout << "Before: num = " << num << std::endl;
    ref = 20;         // changing through ref changes num too
    std::cout << "After changing ref: num = " << num << std::endl;

    addTen(num);      // passes num by reference into the function
    std::cout << "After addTen(num): num = " << num << std::endl;

    return 0;
}