#include <doctest/doctest.h>

#include <optional>
#include <stdexcept>

#include "number_theory/discrete_log.hpp"

using namespace ps::number_theory;

TEST_CASE("baby-step giant-step finds the smallest exponent") {
    CHECK(discrete_log(2, 1, 5) == 0);
    CHECK(discrete_log(2, 3, 5) == 3);
    CHECK(discrete_log(3, 13, 17) == 4);
    CHECK_FALSE(discrete_log(4, 3, 7).has_value());
    CHECK(discrete_log(5, 0, 1) == 0);
    CHECK(discrete_log(2, 0, 8) == 3);
    CHECK(discrete_log(6, 1, 9) == 0);
    CHECK_FALSE(discrete_log(6, 2, 9).has_value());
    const long long p = 1'000'000'007LL;
    const long long x = 123'456'789;
    const auto found = discrete_log(5, mod_pow(5, x, p), p);
    REQUIRE(found.has_value());
    CHECK(mod_pow(5, *found, p) == mod_pow(5, x, p));
    CHECK(*found <= x);
    CHECK_THROWS_AS(discrete_log(2, 3, 0), std::invalid_argument);
    for (long long m = 1; m <= 60; ++m) {
        for (long long a = 0; a < m; ++a) {
            for (long long b = 0; b < m; ++b) {
                std::optional<long long> expected;
                long long value = 1 % m;
                for (long long e = 0; e <= 2 * m; ++e) {
                    if (value == b) {
                        expected = e;
                        break;
                    }
                    value = value * a % m;
                }
                REQUIRE(discrete_log(a, b, m) == expected);
            }
        }
    }
}
