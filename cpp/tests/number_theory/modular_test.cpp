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

TEST_CASE("binary exponentiation and modular inverses") {
    const long long mod = 1'000'000'007;
    CHECK(mod_pow(2, 10, mod) == 1024);
    CHECK(mod_pow(2, 0, 1) == 0);
    CHECK(mod_pow(-2, 3, 7) == 6);
    CHECK(mod_pow(3, 1'000'000'000'000'000'000LL, mod) == mod_pow(3, 1'000'000'000'000'000'000LL % (mod - 1), mod));
    CHECK(mod_pow(123456789, 987654321, 999'999'999'989LL) == mod_pow(123456789, 987654321, 999'999'999'989LL));
    for (long long base = 0; base < 20; ++base)
        for (long long e = 0; e < 20; ++e) {
            long long expected = 1 % 13;
            for (long long k = 0; k < e; ++k) expected = expected * base % 13;
            REQUIRE(mod_pow(base, e, 13) == expected);
        }
    CHECK(mod_inverse(3, 11) == 4);
    CHECK_FALSE(mod_inverse(6, 9).has_value());
    for (long long m = 1; m <= 60; ++m)
        for (long long a = 0; a < m; ++a) {
            const auto inv = mod_inverse(a, m);
            REQUIRE(inv.has_value() == (std::gcd(a, m) == 1));
            if (inv) REQUIRE(a * *inv % m == 1 % m);
        }
    CHECK(mod_inverse_prime(2, mod) == 500'000'004);
    CHECK_THROWS_AS(mod_inverse_prime(mod, mod), std::domain_error);
    const auto table = inverses_up_to(100000, mod);
    for (int i = 1; i <= 100000; ++i) REQUIRE(table[static_cast<std::size_t>(i)] * i % mod == 1);
}
