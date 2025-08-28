#include <catch2/catch_test_macros.hpp>
#include <sstream>

#include "cpp_ultimate_boilerplate/core/hello.hpp"
#include "cpp_ultimate_boilerplate/utils/math.hpp"

using namespace cpp_ultimate_boilerplate;

TEST_CASE("Full system integration", "[integration]") {
    SECTION("Hello and Math components work together") {
        // Create hello instance
        core::Hello hello;

        // Test greeting
        std::string greeting = hello.greet("User");
        REQUIRE(greeting == "Hello, User!");

        // Test math operations on greeting length
        int greeting_length = static_cast<int>(greeting.length());
        int doubled = utils::Math::multiply(greeting_length, 2);
        REQUIRE(doubled == 2 * greeting_length);

        // Test division
        double half = utils::Math::divide(static_cast<double>(greeting_length), 2.0);
        REQUIRE(half > 0);
    }

    SECTION("Multiple component interaction") {
        core::Hello hello;

        // Generate multiple greetings
        std::vector<std::string> names = {"Alice", "Bob", "Charlie"};
        std::vector<std::string> greetings;

        for (const auto& name : names) {
            greetings.push_back(hello.greet(name));
        }

        // Calculate total length
        int total_length = 0;
        for (const auto& greeting : greetings) {
            total_length = utils::Math::add(total_length, static_cast<int>(greeting.length()));
        }

        REQUIRE(total_length > 0);
        REQUIRE(greetings.size() == 3);
    }
}