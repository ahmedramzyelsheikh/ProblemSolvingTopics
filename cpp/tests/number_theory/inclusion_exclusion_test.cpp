#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

#include "number_theory/inclusion_exclusion.hpp"

using namespace ps::number_theory;

TEST_CASE("count numbers divisible by at least one divisor") {
    CHECK(count_divisible_by_any(20, {2, 5}) == 12);
    CHECK(count_divisible_by_any(20, {}) == 0);
    CHECK(count_divisible_by_any(1'000'000'000'000'000'000LL, {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71}) > 0);
    std::mt19937_64 rng(141);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const auto n = static_cast<long long>(rng() % 500);
        std::vector<long long> ds(rng() % 6);
        for (auto& d : ds) d = 1 + static_cast<long long>(rng() % 30);
        long long expected = 0;
        for (long long x = 1; x <= n; ++x)
            expected += std::any_of(ds.begin(), ds.end(), [&](long long d) { return x % d == 0; }) ? 1 : 0;
        REQUIRE(count_divisible_by_any(n, ds) == expected);
    }
}

TEST_CASE("count numbers coprime to x") {
    CHECK(count_coprime_up_to(36, 36) == 12);
    CHECK(count_coprime_up_to(0, 5) == 0);
    for (long long x = 1; x <= 80; ++x)
        for (long long n = 0; n <= 120; n += 7) {
            long long expected = 0;
            for (long long k = 1; k <= n; ++k) expected += std::gcd(k, x) == 1 ? 1 : 0;
            REQUIRE(count_coprime_up_to(n, x) == expected);
        }
}

TEST_CASE("derangements") {
    const long long known[] = {1, 0, 1, 2, 9, 44, 265, 1854, 14833, 133496};
    for (int n = 0; n < 10; ++n) REQUIRE(derangements(n) == known[n]);
    for (int n = 2; n <= 20; ++n) REQUIRE(derangements(n) == (n - 1) * (derangements(n - 1) + derangements(n - 2)));
    for (int n = 1; n <= 8; ++n) {
        std::vector<int> p(static_cast<std::size_t>(n));
        std::iota(p.begin(), p.end(), 0);
        long long count = 0;
        do {
            bool fixed = false;
            for (int i = 0; i < n; ++i) fixed = fixed || p[static_cast<std::size_t>(i)] == i;
            count += fixed ? 0 : 1;
        } while (std::next_permutation(p.begin(), p.end()));
        REQUIRE(derangements(n) == count);
    }
}
