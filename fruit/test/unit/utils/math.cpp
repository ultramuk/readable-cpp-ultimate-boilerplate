#include "cpp_ultimate_boilerplate/utils/math.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <stdexcept>

using namespace cpp_ultimate_boilerplate::utils;

TEST_CASE("Math operations", "[math]") {
    SECTION("Addition") {
        REQUIRE(Math::add(2, 3) == 5);
        REQUIRE(Math::add(-2, 3) == 1);
        REQUIRE(Math::add(-2, -3) == -5);
        REQUIRE(Math::add(0, 0) == 0);
    }

    SECTION("Subtraction") {
        REQUIRE(Math::subtract(5, 3) == 2);
        REQUIRE(Math::subtract(3, 5) == -2);
        REQUIRE(Math::subtract(-2, -3) == 1);
        REQUIRE(Math::subtract(0, 0) == 0);
    }

    SECTION("Multiplication") {
        REQUIRE(Math::multiply(2, 3) == 6);
        REQUIRE(Math::multiply(-2, 3) == -6);
        REQUIRE(Math::multiply(-2, -3) == 6);
        REQUIRE(Math::multiply(0, 100) == 0);
    }

    SECTION("Division") {
        REQUIRE_THAT(Math::divide(6.0, 2.0), Catch::Matchers::WithinRel(3.0, 0.001));
        REQUIRE_THAT(Math::divide(-6.0, 2.0), Catch::Matchers::WithinRel(-3.0, 0.001));
        REQUIRE_THAT(Math::divide(1.0, 3.0), Catch::Matchers::WithinRel(0.333333, 0.001));

        REQUIRE_THROWS_AS(Math::divide(1.0, 0.0), std::invalid_argument);
        REQUIRE_THROWS_WITH(Math::divide(1.0, 0.0), "Division by zero");
    }
}