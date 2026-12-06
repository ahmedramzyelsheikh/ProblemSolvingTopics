#include <doctest/doctest.h>

#include <cmath>
#include <random>
#include <vector>

#include "geometry/point.hpp"

using namespace ps::geometry;

TEST_CASE("cross, dot and orientation") {
    const Point a{1, 2};
    const Point b{3, -1};
    CHECK(dot(a, b) == 1);
    CHECK(cross(a, b) == -7);
    CHECK(orientation({0, 0}, {4, 0}, {1, 3}) == 1);
    CHECK(orientation({0, 0}, {4, 0}, {1, -3}) == -1);
    CHECK(orientation({0, 0}, {4, 4}, {-2, -2}) == 0);
    CHECK(distance_to_line({0, 5}, {-3, 0}, {7, 0}) == doctest::Approx(5.0));
}

TEST_CASE("orientation agrees with the sign of the triangle area in floating point") {
    std::mt19937_64 rng(12001);
    for (int iteration = 0; iteration < 20000; ++iteration) {
        const auto coordinate = [&] { return static_cast<long long>(rng() % 2001) - 1000; };
        const Point a{coordinate(), coordinate()};
        const Point b{coordinate(), coordinate()};
        const Point c{coordinate(), coordinate()};
        const double area = (static_cast<double>(b.x) - a.x) * (static_cast<double>(c.y) - a.y) -
                            (static_cast<double>(b.y) - a.y) * (static_cast<double>(c.x) - a.x);
        REQUIRE(orientation(a, b, c) == (area > 0) - (area < 0));
        REQUIRE(orientation(a, b, c) == -orientation(a, c, b));
    }
}

TEST_CASE("sorting by argument matches atan2 and keeps equal arguments together") {
    std::mt19937_64 rng(12002);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<Point> points(1 + rng() % 40);
        for (auto& p : points) p = {static_cast<long long>(rng() % 9) - 4, static_cast<long long>(rng() % 9) - 4};
        sort_by_argument(points);
        const auto argument = [](Point p) { return p.x == 0 && p.y == 0 ? 0.0 : std::atan2(static_cast<double>(p.y), static_cast<double>(p.x)); };
        for (std::size_t i = 0; i + 1 < points.size(); ++i) {
            REQUIRE(argument(points[i]) <= argument(points[i + 1]) + 1e-12);
        }
    }
}
