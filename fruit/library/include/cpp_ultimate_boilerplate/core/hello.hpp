#ifndef CPP_ULTIMATE_BOILERPLATE_CORE_HELLO_HPP
#define CPP_ULTIMATE_BOILERPLATE_CORE_HELLO_HPP

#include <string>

namespace cpp_ultimate_boilerplate {
namespace core {

class Hello {
   public:
    Hello() = default;
    ~Hello() = default;

    std::string greet(const std::string& name) const;
    void print_greeting() const;

   private:
    std::string default_name_ = "World";
};

}  // namespace core
}  // namespace cpp_ultimate_boilerplate

#endif  // CPP_ULTIMATE_BOILERPLATE_CORE_HELLO_HPP