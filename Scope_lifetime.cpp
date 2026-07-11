#include <iostream>

int main() {
    int x = 10;   // x is born here, lives until main() ends

    {
        int y = 20;   // y is born here
        std::cout << "Inside block: x = " << x << ", y = " << y << std::endl;
    }   // y is destroyed HERE, automatically, when this block ends

    std::cout << "Outside block: x = " << x << std::endl;
    // std::cout << y; // this would be a compile ERROR - y no longer exists here

    // Demonstrating WHY a dangling pointer is dangerous (commented out on purpose,
    // since actually running this is undefined behavior):
    //
    // int *dangerousPtr;
    // {
    //     int temp = 99;
    //     dangerousPtr = &temp;
    // } // temp is destroyed here - dangerousPtr now points to invalid memory
    // std::cout << *dangerousPtr; // UNDEFINED BEHAVIOR - never do this

    std::cout << "Lesson: never let a pointer outlive the variable it points to." << std::endl;

    return 0;
}