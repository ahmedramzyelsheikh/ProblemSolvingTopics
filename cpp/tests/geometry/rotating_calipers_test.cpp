#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

#include "geometry/rotating_calipers.hpp"

using namespace ps::geometry;

TEST_CASE("diameter and width of a rectangle") {
    const std::vector<Point> rectangle{{0, 0}, {6, 0}, {6, 2}, {0, 2}, {3, 1}};
    const auto [d2, pair] = farthest_pair(rectangle);
    CHECK(d2 == 40);
    CHECK(norm2(pair.second - pair.first) == 40);
    CHECK(width(rectangle) == doctest::Approx(2.0));
    CHECK(width({{0, 0}, {5, 5}}) == 0.0);
}

TEST_CASE("rotating calipers match brute force") {
    std::mt19937_64 rng(12501);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int range = 1 + static_cast<int>(rng() % (iteration % 2 ? 1000 : 6));
        std::vector<Point> points(1 + rng() % 30);
        for (auto& p : points) {
            p = {static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range,
                 static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range};
        }
        long long best = 0;
        for (const Point& a : points) {
            for (const Point& b : points) best = std::max(best, norm2(b - a));
        }
        const auto [d2, pair] = farthest_pair(points);
        REQUIRE(d2 == best);
        REQUIRE(norm2(pair.second - pair.first) == best);

        const std::vector<Point> hull = convex_hull(points);
        double expected = 0;
        if (hull.size() >= 3) {
            expected = 1e300;
            for (std::size_t i = 0; i < hull.size(); ++i) {
                const Point a = hull[i];
                const Point b = hull[(i + 1) % hull.size()];
                double farthest = 0;
                for (const Point& p : points) farthest = std::max(farthest, distance_to_line(p, a, b));
                expected = std::min(expected, farthest);
            }
        }
        REQUIRE(width(points) == doctest::Approx(expected).epsilon(1e-9));
    }
}
