#include <iostream>

// A class demonstrating RAII: acquire a resource in the constructor,
// release it automatically in the destructor - guaranteed cleanup.
class ManagedResource {
    private:
        int *data;

    public:
        ManagedResource() {
            data = new int[10];   // acquire: allocate memory
            std::cout << "[ManagedResource] Memory acquired." << std::endl;
        }

        void setValue(int index, int value) {
            data[index] = value;
        }

        int getValue(int index) const {
            return data[index];
        }

        ~ManagedResource() {
            delete[] data;   // release: guaranteed to run when object goes out of scope
            std::cout << "[ManagedResource] Memory released." << std::endl;
        }
};

int main() {
    std::cout << "Before block" << std::endl;
    {
        ManagedResource res;   // constructor runs here - memory acquired
        res.setValue(0, 123);
        std::cout << "Value stored: " << res.getValue(0) << std::endl;
    }   // <<< destructor runs HERE automatically - memory released, guaranteed
    std::cout << "After block - resource was cleaned up automatically." << std::endl;

    return 0;
}