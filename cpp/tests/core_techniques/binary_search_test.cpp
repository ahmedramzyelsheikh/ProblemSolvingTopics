#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <limits>
#include <random>
#include <vector>

#include "core_techniques/binary_search.hpp"

using namespace ps::core_techniques;
using Array = std::vector<long long>;

TEST_CASE("lower and upper bound match the standard library") {
    std::mt19937_64 rng(3);
    for (int iteration = 0; iteration < 500; ++iteration) {
        Array a(rng() % 30);
        for (auto& x : a) x = static_cast<long long>(rng() % 15);
        std::sort(a.begin(), a.end());
        for (long long x = -1; x <= 16; ++x) {
            const auto lower = static_cast<std::size_t>(std::lower_bound(a.begin(), a.end(), x) - a.begin());
            const auto upper = static_cast<std::size_t>(std::upper_bound(a.begin(), a.end(), x) - a.begin());
            REQUIRE(lower_bound_index(a, x) == lower);
            REQUIRE(upper_bound_index(a, x) == upper);
        }
    }
}

TEST_CASE("lower bound example from the trace") {
    const Array a{1, 3, 3, 5, 7, 7, 9, 11};
    CHECK(lower_bound_index(a, 7) == 4);
    CHECK(upper_bound_index(a, 7) == 6);
    CHECK(upper_bound_index(a, 7) - lower_bound_index(a, 7) == 2);
    CHECK(lower_bound_index(a, 12) == a.size());
    CHECK(lower_bound_index(a, 0) == 0);
}

TEST_CASE("first_true and last_true find the boundary of a monotone predicate") {
    for (long long boundary = -20; boundary <= 20; ++boundary) {
        CHECK(first_true(-10, 10, [&](long long x) { return x >= boundary; }) == std::clamp(boundary, -10LL, 11LL));
        CHECK(last_true(-10, 10, [&](long long x) { return x <= boundary; }) == std::clamp(boundary, -11LL, 10LL));
    }
}

TEST_CASE("first_true works on the full 64-bit range") {
    constexpr long long kMin = std::numeric_limits<long long>::min();
    constexpr long long kMax = std::numeric_limits<long long>::max();
    CHECK(first_true(kMin, kMax - 1, [](long long x) { return x >= 123; }) == 123);
    CHECK(first_true(kMin, kMax - 1, [](long long x) { return x >= kMin; }) == kMin);
}

TEST_CASE("integer square root") {
    CHECK(isqrt(0) == 0);
    CHECK(isqrt(15) == 3);
    CHECK(isqrt(16) == 4);
    CHECK(isqrt(1'000'000'000'000'000'000LL) == 1'000'000'000LL);
    CHECK(isqrt(std::numeric_limits<long long>::max()) == 3'037'000'499LL);
    for (long long n = 0; n < 5000; ++n) {
        const long long r = isqrt(n);
        REQUIRE(r * r <= n);
        REQUIRE((r + 1) * (r + 1) > n);
    }
}

TEST_CASE("bisection on real numbers") {
    const double root2 = bisect(0, 2, [](double x) { return x * x >= 2; });
    CHECK(std::abs(root2 - std::sqrt(2.0)) < 1e-12);
    const double cube = bisect(-10, 10, [](double x) { return x * x * x >= -27; });
    CHECK(std::abs(cube + 3) < 1e-12);
}

TEST_CASE("factory machines") {
    CHECK(factory_machines({3, 2, 5}, 7) == 8);
    CHECK(factory_machines({1}, 1'000'000'000) == 1'000'000'000);
    CHECK(factory_machines({1'000'000'000}, 1'000'000'000) == 1'000'000'000'000'000'000LL);
    std::mt19937_64 rng(21);
    for (int iteration = 0; iteration < 200; ++iteration) {
        Array machines(1 + rng() % 4);
        for (auto& t : machines) t = 1 + static_cast<long long>(rng() % 6);
        const long long products = 1 + static_cast<long long>(rng() % 20);
        long long time = 0;
        while (true) {
            long long made = 0;
            for (long long t : machines) made += time / t;
            if (made >= products) break;
            ++time;
        }
        REQUIRE(factory_machines(machines, products) == time);
    }
}
