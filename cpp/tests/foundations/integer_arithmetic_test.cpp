#include <doctest/doctest.h>

#include <limits>

#include "foundations/integer_arithmetic.hpp"

using namespace ps::foundations;

constexpr long long kMax = std::numeric_limits<long long>::max();
constexpr long long kMin = std::numeric_limits<long long>::min();

TEST_CASE("floor and ceil division round toward the correct infinity") {
    CHECK(floor_div(7, 2) == 3);
    CHECK(floor_div(-7, 2) == -4);
    CHECK(floor_div(7, -2) == -4);
    CHECK(floor_div(-7, -2) == 3);
    CHECK(floor_div(-6, 2) == -3);
    CHECK(ceil_div(7, 2) == 4);
    CHECK(ceil_div(-7, 2) == -3);
    CHECK(ceil_div(7, -2) == -3);
    CHECK(ceil_div(-7, -2) == 4);
    CHECK(ceil_div(6, 3) == 2);
}

TEST_CASE("theatre square needs 64-bit arithmetic") {
    const long long n = 1'000'000'000, m = 1'000'000'000, a = 1;
    CHECK(ceil_div(n, a) * ceil_div(m, a) == 1'000'000'000'000'000'000LL);
}

TEST_CASE("midpoint never overflows") {
    CHECK(midpoint(2, 9) == 5);
    CHECK(midpoint(-9, -2) == -6);
    CHECK(midpoint(kMax, kMax - 2) == kMax - 1);
    CHECK(midpoint(kMin, kMax) == -1);
    CHECK(midpoint(kMin, kMin) == kMin);
}

TEST_CASE("modular helpers keep values in [0, m)") {
    const long long mod = 1'000'000'007;
    CHECK(normalize_mod(-1, mod) == mod - 1);
    CHECK(normalize_mod(-mod, mod) == 0);
    CHECK(normalize_mod(3 * mod + 5, mod) == 5);
    CHECK(add_mod(mod - 1, mod - 1, mod) == mod - 2);
    CHECK(sub_mod(3, 5, mod) == mod - 2);
    CHECK(mul_mod(mod - 1, mod - 1, mod) == 1);
    const long long big = 1'000'000'000'000'000'003LL;
    CHECK(mul_mod(big - 1, big - 1, big) == 1);
}

TEST_CASE("overflow detection") {
    CHECK(add_overflows(kMax, 1));
    CHECK(add_overflows(kMin, -1));
    CHECK_FALSE(add_overflows(kMax, -1));
    CHECK(mul_overflows(3'037'000'500LL, 3'037'000'500LL));
    CHECK_FALSE(mul_overflows(3'037'000'499LL, 3'037'000'499LL));
    CHECK(mul_overflows(kMin, -1));
}
