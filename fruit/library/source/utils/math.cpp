#include "cpp_ultimate_boilerplate/utils/math.hpp"

#include <stdexcept>

namespace cpp_ultimate_boilerplate {
namespace utils {

int Math::add(int a, int b) {
    return a + b;
}

int Math::subtract(int a, int b) {
    return a - b;
}

int Math::multiply(int a, int b) {
    return a * b;
}

double Math::divide(double a, double b) {
    if (b == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    return a / b;
}

}  // namespace utils
}  // namespace cpp_ultimate_boilerplate