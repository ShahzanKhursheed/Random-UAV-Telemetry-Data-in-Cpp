#include <iostream>

class Animal {
    public:
        virtual void speak() {   // "virtual" allows child classes to override this
            std::cout << "Some generic animal sound" << std::endl;
        }
};

class Dog : public Animal {   // Dog INHERITS from Animal
    public:
        void speak() override {   // "override" replaces the parent's version
            std::cout << "Woof!" << std::endl;
        }
};

class Cat : public Animal {
    public:
        void speak() override {
            std::cout << "Meow!" << std::endl;
        }
};

int main() {
    Animal *a1 = new Dog();   // pointer to base class, but holding a Dog
    Animal *a2 = new Cat();   // same base pointer type, holding a Cat

    a1->speak();   // prints "Woof!" - polymorphism picks the REAL object's version
    a2->speak();   // prints "Meow!"

    delete a1;
    delete a2;

    return 0;
}