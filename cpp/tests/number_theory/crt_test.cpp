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

TEST_CASE("Chinese remainder theorem") {
    const auto solution = chinese_remainder({{2, 3}, {3, 5}, {2, 7}});
    REQUIRE(solution.has_value());
    CHECK(solution->remainder == 23);
    CHECK(solution->modulus == 105);
    CHECK_FALSE(chinese_remainder({{1, 4}, {2, 6}}).has_value());
    CHECK(chinese_remainder({{3, 4}, {5, 6}})->remainder == 11);
    CHECK(chinese_remainder({{3, 4}, {5, 6}})->modulus == 12);
    CHECK(chinese_remainder({})->modulus == 1);
    const auto big = chinese_remainder({{1, 1'000'000'007LL}, {2, 998'244'353LL}});
    REQUIRE(big.has_value());
    CHECK(big->remainder % 1'000'000'007LL == 1);
    CHECK(big->remainder % 998'244'353LL == 2);
    std::mt19937_64 rng(124);
    for (int iteration = 0; iteration < 500; ++iteration) {
        std::vector<Congruence> system(1 + rng() % 3);
        long long product = 1;
        for (auto& c : system) {
            c.modulus = 1 + static_cast<long long>(rng() % 12);
            c.remainder = static_cast<long long>(rng() % 30) - 10;
            product *= c.modulus;
        }
        long long first = -1;
        for (long long x = 0; x < product; ++x) {
            bool ok = true;
            for (const auto& c : system) ok = ok && ((x - c.remainder) % c.modulus + c.modulus) % c.modulus == 0;
            if (ok) {
                first = x;
                break;
            }
        }
        const auto result = chinese_remainder(system);
        REQUIRE(result.has_value() == (first >= 0));
        if (result) {
            REQUIRE(result->remainder == first);
            long long l = 1;
            for (const auto& c : system) l = lcm(l, c.modulus);
            REQUIRE(result->modulus == l);
        }
    }
}
