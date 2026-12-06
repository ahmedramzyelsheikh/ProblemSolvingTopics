#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <vector>

#include "geometry/convex_hull.hpp"
#include "geometry/segments.hpp"

using namespace ps::geometry;

namespace {

// p lies in the convex hull of the other points: on a segment or in a (closed) triangle of them.
bool covered_by_others(const std::vector<Point>& points, std::size_t index) {
    const Point p = points[index];
    const std::size_t n = points.size();
    for (std::size_t i = 0; i < n; ++i) {
        if (i == index) continue;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (j == index) continue;
            if (on_segment(p, points[i], points[j])) return true;
            for (std::size_t k = j + 1; k < n; ++k) {
                if (k == index) continue;
                const long long a = cross(points[i], points[j], p);
                const long long b = cross(points[j], points[k], p);
                const long long c = cross(points[k], points[i], p);
                if ((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0)) {
                    if (cross(points[i], points[j], points[k]) != 0) return true;
                }
            }
        }
    }
    return false;
}

// p is on the boundary of the hull: some line through p and another point has every point on one closed side.
bool on_hull_boundary(const std::vector<Point>& points, std::size_t index) {
    if (points.size() == 1) return true;
    for (std::size_t q = 0; q < points.size(); ++q) {
        if (q == index) continue;
        bool left = true;
        bool right = true;
        for (const Point& r : points) {
            const long long side = cross(points[index], points[q], r);
            left = left && side >= 0;
            right = right && side <= 0;
        }
        if (left || right) return true;
    }
    return false;
}

}

TEST_CASE("convex hull of a small set, with and without collinear points") {
    const std::vector<Point> points{{0, 0}, {2, 0}, {4, 0}, {4, 4}, {0, 4}, {2, 2}, {1, 3}, {0, 2}};
    CHECK(convex_hull(points) == std::vector<Point>{{0, 0}, {4, 0}, {4, 4}, {0, 4}});
    CHECK(convex_hull(points, true) == std::vector<Point>{{0, 0}, {2, 0}, {4, 0}, {4, 4}, {0, 4}, {0, 2}});
    CHECK(convex_hull({{1, 1}, {2, 2}, {3, 3}}) == std::vector<Point>{{1, 1}, {3, 3}});
    CHECK(convex_hull({{1, 1}, {2, 2}, {3, 3}}, true) == std::vector<Point>{{1, 1}, {2, 2}, {3, 3}});
}

TEST_CASE("hull corners and boundary points match brute force") {
    std::mt19937_64 rng(12401);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int range = 1 + static_cast<int>(rng() % 5);
        std::set<Point> unique;
        const int n = 1 + static_cast<int>(rng() % 10);
        for (int i = 0; i < n; ++i) {
            unique.insert({static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range,
                           static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range});
        }
        const std::vector<Point> points(unique.begin(), unique.end());
        std::set<Point> corners;
        std::set<Point> boundary;
        for (std::size_t i = 0; i < points.size(); ++i) {
            if (!covered_by_others(points, i)) corners.insert(points[i]);
            if (on_hull_boundary(points, i)) boundary.insert(points[i]);
        }
        const std::vector<Point> strict = convex_hull(points);
        const std::vector<Point> full = convex_hull(points, true);
        REQUIRE(std::set<Point>(strict.begin(), strict.end()) == corners);
        REQUIRE(std::set<Point>(full.begin(), full.end()) == boundary);
        REQUIRE(strict.size() == corners.size());
        REQUIRE(full.size() == boundary.size());
        if (strict.size() >= 3) {
            for (std::size_t i = 0; i < strict.size(); ++i) {
                REQUIRE(cross(strict[i], strict[(i + 1) % strict.size()], strict[(i + 2) % strict.size()]) > 0);
            }
            for (std::size_t i = 0; i < full.size(); ++i) {
                REQUIRE(cross(full[i], full[(i + 1) % full.size()], full[(i + 2) % full.size()]) >= 0);
            }
        }
    }
}
