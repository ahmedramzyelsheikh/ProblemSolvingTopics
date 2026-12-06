#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

#include "geometry/polygon_area.hpp"

using namespace ps::geometry;

namespace {

// A random simple polygon, star-shaped around the origin: vertices with strictly increasing angles, gaps below π.
std::vector<Point> random_star_polygon(std::mt19937_64& rng, int range, int count) {
    while (true) {
        std::vector<Point> points;
        for (int i = 0; i < count; ++i) {
            const Point p{static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range,
                          static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range};
            if (p.x != 0 || p.y != 0) points.push_back(p);
        }
        sort_by_argument(points);
        std::vector<Point> polygon;
        for (const Point& p : points) {
            if (!polygon.empty() && cross(polygon.back(), p) == 0 && dot(polygon.back(), p) > 0) continue;
            polygon.push_back(p);
        }
        bool ok = polygon.size() >= 3;
        for (std::size_t i = 0; ok && i < polygon.size(); ++i) ok = cross(polygon[i], polygon[(i + 1) % polygon.size()]) > 0;
        if (ok) return polygon;
    }
}

// -1 outside, 0 boundary, 1 inside — crossing number with exact boundary detection.
int locate(const std::vector<Point>& polygon, Point p) {
    bool inside = false;
    const std::size_t n = polygon.size();
    for (std::size_t i = 0; i < n; ++i) {
        const Point a = polygon[i];
        const Point b = polygon[(i + 1) % n];
        if (cross(a, b, p) == 0 && std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) && std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y)) return 0;
        if ((a.y > p.y) != (b.y > p.y)) {
            const long long side = cross(a, b, p);
            if ((side > 0) == (b.y > a.y)) inside = !inside;
        }
    }
    return inside ? 1 : -1;
}

}

TEST_CASE("area, lattice points and centroid of simple examples") {
    const std::vector<Point> square{{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    CHECK(twice_signed_area(square) == 32);
    CHECK(area(square) == doctest::Approx(16.0));
    CHECK(boundary_lattice_points(square) == 16);
    CHECK(interior_lattice_points(square) == 9);
    const auto [cx, cy] = centroid(square);
    CHECK(cx == doctest::Approx(2.0));
    CHECK(cy == doctest::Approx(2.0));
    const std::vector<Point> clockwise{{0, 0}, {0, 4}, {4, 4}, {4, 0}};
    CHECK(twice_signed_area(clockwise) == -32);
}

TEST_CASE("Pick's theorem matches counting lattice points directly") {
    std::mt19937_64 rng(12201);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int range = 2 + static_cast<int>(rng() % 9);
        const std::vector<Point> polygon = random_star_polygon(rng, range, 3 + static_cast<int>(rng() % 10));
        long long inside = 0;
        long long boundary = 0;
        for (long long x = -range; x <= range; ++x) {
            for (long long y = -range; y <= range; ++y) {
                const int where = locate(polygon, {x, y});
                inside += where == 1;
                boundary += where == 0;
            }
        }
        REQUIRE(twice_signed_area(polygon) > 0);
        REQUIRE(boundary_lattice_points(polygon) == boundary);
        REQUIRE(interior_lattice_points(polygon) == inside);
        REQUIRE(twice_signed_area(polygon) == 2 * inside + boundary - 2);
    }
}

TEST_CASE("centroid matches a fan of triangles") {
    std::mt19937_64 rng(12202);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::vector<Point> polygon = random_star_polygon(rng, 50, 3 + static_cast<int>(rng() % 12));
        double weight = 0;
        double sx = 0;
        double sy = 0;
        for (std::size_t i = 0; i < polygon.size(); ++i) {
            const Point a = polygon[i];
            const Point b = polygon[(i + 1) % polygon.size()];
            const double w = static_cast<double>(cross(a, b));  // triangle (origin, a, b), signed
            weight += w;
            sx += w * static_cast<double>(a.x + b.x) / 3.0;
            sy += w * static_cast<double>(a.y + b.y) / 3.0;
        }
        const auto [cx, cy] = centroid(polygon);
        REQUIRE(cx == doctest::Approx(sx / weight).epsilon(1e-9));
        REQUIRE(cy == doctest::Approx(sy / weight).epsilon(1e-9));
    }
}
