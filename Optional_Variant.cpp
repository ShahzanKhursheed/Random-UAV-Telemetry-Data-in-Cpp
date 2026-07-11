#include <iostream>
#include <optional>
#include <variant>
#include <string>

// optional - represents "maybe there's a value, maybe not"
std::optional<int> findEvenNumber(int n) {
    if (n % 2 == 0) {
        return n;
    }
    return std::nullopt;   // explicitly "no value"
}

// variant - represents "exactly one of several possible types"
using Data = std::variant<int, std::string>;

void printData(const Data &d) {
    if (std::holds_alternative<int>(d)) {
        std::cout << "Holding an int: " << std::get<int>(d) << std::endl;
    } else if (std::holds_alternative<std::string>(d)) {
        std::cout << "Holding a string: " << std::get<std::string>(d) << std::endl;
    }
}

int main() {
    std::optional<int> result1 = findEvenNumber(4);
    std::optional<int> result2 = findEvenNumber(7);

    if (result1.has_value()) {
        std::cout << "result1 has value: " << result1.value() << std::endl;
    }
    if (!result2.has_value()) {
        std::cout << "result2 has no value (7 is odd)." << std::endl;
    }

    Data d1 = 42;
    Data d2 = std::string("hello");

    printData(d1);
    printData(d2);

    return 0;
}