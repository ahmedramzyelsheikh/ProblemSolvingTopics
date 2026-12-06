#include <doctest/doctest.h>

#include <cmath>
#include <random>
#include <vector>

#include "geometry/point_in_polygon.hpp"

using namespace ps::geometry;

namespace {

Point random_point(std::mt19937_64& rng, int range) {
    return {static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range,
            static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range};
}

std::vector<Point> random_star_polygon(std::mt19937_64& rng, int range, int count) {
    while (true) {
        std::vector<Point> points;
        for (int i = 0; i < count; ++i) {
            const Point p = random_point(rng, range);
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

// A random strictly convex polygon: random edge vectors summing to zero, sorted by angle, parallel ones merged.
std::vector<Point> random_convex_polygon(std::mt19937_64& rng, int range, int edges) {
    while (true) {
        std::vector<Point> vectors;
        Point sum{0, 0};
        for (int i = 0; i < edges; ++i) {
            const Point v = random_point(rng, range);
            if (v.x == 0 && v.y == 0) continue;
            vectors.push_back(v);
            sum = sum + v;
        }
        if (sum.x != 0 || sum.y != 0) vectors.push_back(Point{0, 0} - sum);
        sort_by_argument(vectors);
        std::vector<Point> merged;
        for (const Point& v : vectors) {
            if (!merged.empty() && cross(merged.back(), v) == 0 && dot(merged.back(), v) > 0) merged.back() = merged.back() + v;
            else merged.push_back(v);
        }
        if (merged.size() >= 2 && cross(merged.back(), merged.front()) == 0 && dot(merged.back(), merged.front()) > 0) {
            merged.front() = merged.front() + merged.back();
            merged.pop_back();
        }
        if (merged.size() < 3) continue;
        std::vector<Point> polygon{Point{0, 0}};
        for (std::size_t i = 0; i + 1 < merged.size(); ++i) polygon.push_back(polygon.back() + merged[i]);
        return polygon;
    }
}

// Independent reference: on an edge → boundary; otherwise the angle swept around p (≈ ±2π inside, 0 outside).
Location reference(const std::vector<Point>& polygon, Point p) {
    double total = 0;
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        const Point a = polygon[i] - p;
        const Point b = polygon[(i + 1) % polygon.size()] - p;
        if (on_segment(p, polygon[i], polygon[(i + 1) % polygon.size()])) return Location::kBoundary;
        total += std::atan2(static_cast<double>(cross(a, b)), static_cast<double>(dot(a, b)));
    }
    return std::abs(total) > 3.0 ? Location::kInside : Location::kOutside;
}

}

TEST_CASE("point in polygon on a concave example") {
    const std::vector<Point> polygon{{0, 0}, {6, 0}, {6, 6}, {3, 2}, {0, 6}};
    CHECK(locate(polygon, {1, 1}) == Location::kInside);
    CHECK(locate(polygon, {3, 4}) == Location::kOutside);
    CHECK(locate(polygon, {3, 0}) == Location::kBoundary);
    CHECK(locate(polygon, {3, 2}) == Location::kBoundary);
    CHECK(locate(polygon, {7, 0}) == Location::kOutside);
    CHECK(winding_number(polygon, {1, 1}) == 1);
}

TEST_CASE("ray casting and winding number agree with the swept angle on random simple polygons") {
    std::mt19937_64 rng(12301);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int range = 3 + static_cast<int>(rng() % 10);
        const std::vector<Point> polygon = random_star_polygon(rng, range, 3 + static_cast<int>(rng() % 12));
        for (long long x = -range - 1; x <= range + 1; ++x) {
            for (long long y = -range - 1; y <= range + 1; ++y) {
                const Location expected = reference(polygon, {x, y});
                REQUIRE(locate(polygon, {x, y}) == expected);
                if (expected != Location::kBoundary) REQUIRE(winding_number(polygon, {x, y}) == (expected == Location::kInside ? 1 : 0));
            }
        }
    }
}

TEST_CASE("the O(log n) convex locator agrees with ray casting") {
    std::mt19937_64 rng(12302);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::vector<Point> polygon = random_convex_polygon(rng, 6, 3 + static_cast<int>(rng() % 10));
        const ConvexPolygonLocator locator(polygon);
        long long min_x = polygon[0].x, max_x = polygon[0].x, min_y = polygon[0].y, max_y = polygon[0].y;
        for (const Point& p : polygon) {
            min_x = std::min(min_x, p.x);
            max_x = std::max(max_x, p.x);
            min_y = std::min(min_y, p.y);
            max_y = std::max(max_y, p.y);
        }
        for (long long x = min_x - 1; x <= max_x + 1; ++x) {
            for (long long y = min_y - 1; y <= max_y + 1; ++y) REQUIRE(locator.locate({x, y}) == locate(polygon, {x, y}));
        }
    }
}
