#include "cpp_ultimate_boilerplate/core/hello.hpp"

#include <fmt/format.h>  // Using external dependency

#include <iostream>

namespace cpp_ultimate_boilerplate {
namespace core {

std::string Hello::greet(const std::string& name) const {
    if (name.empty()) {
        // Using fmt library for formatting
        return fmt::format("Hello, {}!", default_name_);
    }
    return fmt::format("Hello, {}!", name);
}

void Hello::print_greeting() const {
    std::cout << greet(default_name_) << std::endl;
}

}  // namespace core
}  // namespace cpp_ultimate_boilerplate