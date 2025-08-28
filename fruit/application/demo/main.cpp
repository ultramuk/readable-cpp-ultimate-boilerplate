#include <iostream>
#include <string>
#include <vector>

#include "cpp_ultimate_boilerplate/core/hello.hpp"
#include "cpp_ultimate_boilerplate/utils/math.hpp"

using namespace cpp_ultimate_boilerplate;

int main(int argc, char* argv[]) {
    std::cout << "\n=============================================" << std::endl;
    std::cout << "C++ Ultimate Boilerplate Demo Application" << std::endl;
    std::cout << "=============================================\n" << std::endl;

    // Core module demonstration
    core::Hello hello;

    if (argc > 1) {
        // Greet with provided name
        std::string name = argv[1];
        std::cout << hello.greet(name) << std::endl;
    } else {
        // Default greeting
        std::cout << hello.greet("World") << std::endl;
    }

    // Utils module demonstration
    std::cout << "\nMath Operations Demo:" << std::endl;
    std::cout << "---------------------" << std::endl;

    int a = 10, b = 5;
    std::cout << "a = " << a << ", b = " << b << std::endl;
    std::cout << "Addition: " << a << " + " << b << " = " << utils::Math::add(a, b) << std::endl;
    std::cout << "Subtraction: " << a << " - " << b << " = " << utils::Math::subtract(a, b)
              << std::endl;
    std::cout << "Multiplication: " << a << " * " << b << " = " << utils::Math::multiply(a, b)
              << std::endl;

    double x = 10.0, y = 3.0;
    std::cout << "\nx = " << x << ", y = " << y << std::endl;
    std::cout << "Division: " << x << " / " << y << " = " << utils::Math::divide(x, y) << std::endl;

    // Multiple greetings example
    std::cout << "\nMultiple Greetings:" << std::endl;
    std::cout << "-------------------" << std::endl;

    std::vector<std::string> names = {"Alice", "Bob", "Charlie"};
    for (const auto& name : names) {
        std::string greeting = hello.greet(name);
        std::cout << greeting << " (length: " << greeting.length() << ")" << std::endl;
    }

    std::cout << "\n=============================================" << std::endl;
    std::cout << "Demo completed successfully!" << std::endl;
    std::cout << "=============================================\n" << std::endl;

    return 0;
}