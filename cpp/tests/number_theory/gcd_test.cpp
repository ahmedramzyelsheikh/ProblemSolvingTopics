#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "number_theory/crt.hpp"
#include "number_theory/factorization.hpp"
#include "number_theory/gcd.hpp"
#include "number_theory/modular.hpp"
#include "number_theory/sieve.hpp"
#include "number_theory/totient.hpp"

using namespace ps::number_theory;

TEST_CASE("gcd and lcm") {
    CHECK(gcd(12, 18) == 6);
    CHECK(gcd(-12, 18) == 6);
    CHECK(gcd(0, 7) == 7);
    CHECK(gcd(0, 0) == 0);
    CHECK(lcm(4, 6) == 12);
    CHECK(lcm(0, 5) == 0);
    CHECK(lcm(1'000'000'007LL, 998'244'353LL) == 1'000'000'007LL * 998'244'353LL);
    CHECK_THROWS_AS(lcm(4'000'000'000'000'000'000LL, 3), std::overflow_error);
    std::mt19937_64 rng(121);
    for (int iteration = 0; iteration < 2000; ++iteration) {
        const auto a = static_cast<long long>(rng() % 2'000'001) - 1'000'000;
        const auto b = static_cast<long long>(rng() % 2'000'001) - 1'000'000;
        REQUIRE(gcd(a, b) == std::gcd(a, b));
    }
}

TEST_CASE("extended Euclid gives Bezout coefficients") {
    std::mt19937_64 rng(122);
    for (int iteration = 0; iteration < 2000; ++iteration) {
        const auto a = static_cast<long long>(rng() % 2001) - 1000;
        const auto b = static_cast<long long>(rng() % 2001) - 1000;
        const auto [g, x, y] = extended_gcd(a, b);
        REQUIRE(g == std::gcd(a, b));
        REQUIRE(a * x + b * y == g);
    }
}

TEST_CASE("linear Diophantine equations") {
    const auto solution = solve_linear_diophantine(6, 9, 15);
    REQUIRE(solution.has_value());
    CHECK(6 * solution->x + 9 * solution->y == 15);
    CHECK_FALSE(solve_linear_diophantine(6, 9, 10).has_value());
    CHECK_FALSE(solve_linear_diophantine(0, 0, 3).has_value());
    std::mt19937_64 rng(123);
    for (int iteration = 0; iteration < 1000; ++iteration) {
        const auto a = static_cast<long long>(rng() % 41) - 20;
        const auto b = static_cast<long long>(rng() % 41) - 20;
        const auto c = static_cast<long long>(rng() % 201) - 100;
        bool exists = false;
        for (long long x = -200; x <= 200 && !exists; ++x)
            for (long long y = -200; y <= 200 && !exists; ++y) exists = a * x + b * y == c;
        const auto result = solve_linear_diophantine(a, b, c);
        REQUIRE(result.has_value() == exists);
        if (result) {
            for (long long t = -3; t <= 3; ++t) {
                REQUIRE(a * (result->x + t * result->step_x) + b * (result->y + t * result->step_y) == c);
            }
        }
    }
}
