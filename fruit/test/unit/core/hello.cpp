#include "cpp_ultimate_boilerplate/core/hello.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace cpp_ultimate_boilerplate::core;

TEST_CASE("Hello class greeting functionality", "[hello]") {
    Hello hello;

    SECTION("greet with empty name returns default greeting") {
        std::string result = hello.greet("");
        REQUIRE(result == "Hello, World!");
    }

    SECTION("greet with specific name returns personalized greeting") {
        std::string result = hello.greet("Alice");
        REQUIRE(result == "Hello, Alice!");
    }

    SECTION("greet with whitespace name returns personalized greeting") {
        std::string result = hello.greet("  Bob  ");
        REQUIRE(result == "Hello,   Bob  !");
    }
}