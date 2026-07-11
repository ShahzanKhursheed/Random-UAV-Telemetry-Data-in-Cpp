#include <iostream>
#include <memory>   // needed for unique_ptr and shared_ptr

int main() {
    // unique_ptr - only ONE owner, auto-deletes when it goes out of scope
    {
        std::unique_ptr<int> uptr = std::make_unique<int>(10);
        std::cout << "unique_ptr value: " << *uptr << std::endl;
    }   // memory auto-freed here, no manual delete needed
    std::cout << "unique_ptr went out of scope - memory freed automatically." << std::endl;

    // shared_ptr - MULTIPLE owners allowed, freed only when the LAST one is gone
    std::shared_ptr<int> a = std::make_shared<int>(50);
    {
        std::shared_ptr<int> b = a;   // b now shares ownership with a
        std::cout << "a = " << *a << ", b = " << *b << std::endl;
        std::cout << "Current owners (use_count): " << a.use_count() << std::endl;
    }   // b goes out of scope here, but memory is NOT freed - a still owns it
    std::cout << "After b's scope ended, owners remaining: " << a.use_count() << std::endl;

    return 0;
}