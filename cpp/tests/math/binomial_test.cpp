#include <doctest/doctest.h>

#include <random>
#include <stdexcept>

#include "math/binomial.hpp"

using namespace ps::math;

TEST_CASE("binomial coefficients modulo a prime") {
    const long long mod = 1'000'000'007;
    const Binomial binomial(1'000'000, mod);
    CHECK(binomial.choose(5, 2) == 10);
    CHECK(binomial.choose(5, 7) == 0);
    CHECK(binomial.choose(5, -1) == 0);
    CHECK(binomial.choose(1'000'000, 500'000) == 996'692'777);
    CHECK(binomial.arrangements(5, 2) == 20);
    CHECK(binomial.stars_and_bars(3, 2) == 4);
    CHECK(binomial.stars_and_bars(0, 0) == 1);
    CHECK(binomial.stars_and_bars(5, 0) == 0);
    const auto pascal = pascal_triangle(62);
    for (int n = 0; n <= 62; ++n)
        for (int k = 0; k <= n; ++k) REQUIRE(binomial.choose(n, k) == pascal[static_cast<std::size_t>(n)][static_cast<std::size_t>(k)] % mod);
    CHECK(pascal[62][31] == 465428353255261088LL);
    CHECK_THROWS_AS(pascal_triangle(63), std::invalid_argument);
}

TEST_CASE("Lucas' theorem for huge n and a small prime") {
    for (long long p : {2LL, 3LL, 5LL, 7LL, 13LL}) {
        const auto pascal = pascal_triangle(60);
        for (int n = 0; n <= 60; ++n)
            for (int k = 0; k <= n; ++k) REQUIRE(binomial_lucas(n, k, p) == pascal[static_cast<std::size_t>(n)][static_cast<std::size_t>(k)] % p);
    }
    CHECK(binomial_lucas(1'000'000'000'000'000'000LL, 1, 7) == 1'000'000'000'000'000'000LL % 7);
    CHECK(binomial_lucas(10, 3, 2) == 0);
    CHECK(binomial_lucas(7, 3, 2) == 1);
    std::mt19937_64 rng(161);
    const long long p = 1009;
    const Binomial exact(1008 * 3, 1'000'000'007);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const auto n = static_cast<long long>(rng() % 3000);
        const auto k = static_cast<long long>(rng() % (n + 1));
        long long direct = 1;
        for (long long i = 0; i < k; ++i) direct = direct * ((n - i) % p) % p;
        long long denominator = 1;
        for (long long i = 1; i <= k; ++i) denominator = denominator * (i % p) % p;
        if (denominator != 0) REQUIRE(binomial_lucas(n, k, p) == direct * ps::number_theory::mod_inverse_prime(denominator, p) % p);
    }
}
