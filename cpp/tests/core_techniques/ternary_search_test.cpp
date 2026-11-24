#include <doctest/doctest.h>

#include <cmath>
#include <cstdlib>
#include <numbers>
#include <random>
#include <vector>

#include "core_techniques/ternary_search.hpp"

using namespace ps::core_techniques;

namespace {

long long total_distance(const std::vector<long long>& points, long long x) {
    long long sum = 0;
    for (long long p : points) sum += std::llabs(p - x);
    return sum;
}

}

TEST_CASE("integer ternary search on a parabola") {
    const auto f = [](long long x) { return (x - 37) * (x - 37) + 5; };
    CHECK(ternary_min_int(-1000, 1000, f) == 37);
    CHECK(ternary_min_int_thirds(-1000, 1000, f) == 37);
    CHECK(ternary_min_int(37, 37, f) == 37);
    CHECK(ternary_min_int(40, 90, f) == 40);
    CHECK(ternary_min_int(-90, 10, f) == 10);
}

TEST_CASE("integer ternary search returns the first point of a flat minimum") {
    const auto f = [](long long x) { return std::max(std::llabs(x - 10), 3LL); };
    CHECK(ternary_min_int(-100, 100, f) == 7);
    CHECK(f(ternary_min_int_thirds(-100, 100, f)) == 3);
}

TEST_CASE("integer ternary search matches brute force on convex sums of distances") {
    std::mt19937_64 rng(17);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> points(1 + rng() % 8);
        for (auto& p : points) p = static_cast<long long>(rng() % 41) - 20;
        const auto f = [&](long long x) { return total_distance(points, x); };
        long long best = f(-25);
        for (long long x = -25; x <= 25; ++x) best = std::min(best, f(x));
        REQUIRE(f(ternary_min_int(-25, 25, f)) == best);
        REQUIRE(f(ternary_min_int_thirds(-25, 25, f)) == best);
    }
}

TEST_CASE("real ternary search and golden-section search") {
    const auto f = [](double x) { return (x - std::numbers::pi) * (x - std::numbers::pi) + 1; };
    CHECK(std::abs(ternary_min_real(-10, 10, f) - std::numbers::pi) < 1e-6);
    CHECK(std::abs(golden_section_min(-10, 10, f) - std::numbers::pi) < 1e-6);
    const auto g = [](double x) { return std::abs(x + 2.5) + std::abs(x - 1.5); };
    CHECK(g(ternary_min_real(-100, 100, g)) == doctest::Approx(4.0).epsilon(1e-9));
    const auto h = [](double x) { return std::exp(x) - 2 * x; };
    CHECK(std::abs(golden_section_min(-5, 5, h) - std::log(2.0)) < 1e-6);
}
