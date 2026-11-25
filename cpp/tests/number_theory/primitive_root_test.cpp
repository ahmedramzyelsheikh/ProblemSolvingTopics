#include <doctest/doctest.h>

#include <numeric>
#include <set>
#include <stdexcept>

#include "number_theory/primitive_root.hpp"

using namespace ps::number_theory;

TEST_CASE("multiplicative order") {
    CHECK(multiplicative_order(2, 7) == 3);
    CHECK(multiplicative_order(3, 7) == 6);
    CHECK(multiplicative_order(1, 9) == 1);
    CHECK_THROWS_AS(multiplicative_order(6, 9), std::domain_error);
    for (long long m = 2; m <= 300; ++m) {
        for (long long a = 1; a < m; ++a) {
            if (std::gcd(a, m) != 1) continue;
            long long order = 1;
            long long value = a % m;
            while (value != 1 % m) {
                value = value * a % m;
                ++order;
            }
            REQUIRE(multiplicative_order(a, m) == order);
        }
    }
}

TEST_CASE("primitive roots exist exactly for 1, 2, 4, p^k and 2p^k") {
    CHECK(primitive_root(7) == 3);
    CHECK(primitive_root(998'244'353LL) == 3);
    CHECK(primitive_root(1'000'000'007LL) == 5);
    CHECK_FALSE(primitive_root(8).has_value());
    CHECK_FALSE(primitive_root(15).has_value());
    for (long long m = 2; m <= 500; ++m) {
        long long phi = 0;
        for (long long a = 1; a < m; ++a) phi += std::gcd(a, m) == 1;
        long long smallest = -1;
        for (long long g = 1; g < m && smallest < 0; ++g) {
            if (std::gcd(g, m) != 1) continue;
            std::set<long long> powers;
            long long value = 1;
            for (long long e = 0; e < phi; ++e) {
                powers.insert(value);
                value = value * g % m;
            }
            if (static_cast<long long>(powers.size()) == phi) smallest = g;
        }
        const auto root = primitive_root(m);
        REQUIRE(has_primitive_root(m) == (smallest >= 0));
        REQUIRE(root.has_value() == (smallest >= 0));
        if (root) REQUIRE(*root == smallest);
    }
}
