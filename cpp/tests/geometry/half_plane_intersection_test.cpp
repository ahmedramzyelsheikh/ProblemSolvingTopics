#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "geometry/half_plane_intersection.hpp"

using namespace ps::geometry;

namespace {

// Reference: clip the bounding square by every half-plane in turn (Sutherland–Hodgman), O(n²).
std::vector<PointD> clip(std::vector<PointD> polygon, const HalfPlane& h) {
    std::vector<PointD> result;
    const auto inside = [&](PointD r) { return cross(h.d, r - h.p) >= 0; };
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        const PointD a = polygon[i];
        const PointD b = polygon[(i + 1) % polygon.size()];
        if (inside(a)) result.push_back(a);
        if (inside(a) != inside(b)) {
            const double t = cross(h.d, h.p - a) / cross(h.d, b - a);
            result.push_back(a + (b - a) * t);
        }
    }
    return result;
}

}

TEST_CASE("half-plane intersection of a few constraints") {
    // x ≥ 0, y ≥ 0, x + y ≤ 4 → triangle of area 8.
    const std::vector<HalfPlane> planes{{{0, 0}, {0, -1}}, {{0, 0}, {1, 0}}, {{4, 0}, {-1, 1}}};
    CHECK(polygon_area(half_plane_intersection(planes)) == doctest::Approx(8.0));
    // y ≥ 0 and y ≤ 1 inside the box [−10, 10]²: a 20 × 1 strip.
    CHECK(polygon_area(half_plane_intersection({{{0, 0}, {1, 0}}, {{0, 1}, {-1, 0}}}, 10)) == doctest::Approx(20.0));
    // x ≥ 1 and x ≤ 0: empty.
    CHECK(half_plane_intersection({{{1, 0}, {0, -1}}, {{0, 0}, {0, 1}}}, 10).empty());
}

TEST_CASE("half-plane intersection matches clipping the bounding box") {
    std::mt19937_64 rng(12701);
    const double bound = 100;
    for (int iteration = 0; iteration < 1000; ++iteration) {
        std::vector<HalfPlane> planes;
        const int n = 1 + static_cast<int>(rng() % 12);
        for (int i = 0; i < n; ++i) {
            const auto coordinate = [&] { return static_cast<double>(static_cast<int>(rng() % 41) - 20); };
            PointD d{coordinate(), coordinate()};
            if (d.x == 0 && d.y == 0) d = {1, 0};
            planes.push_back({{coordinate(), coordinate()}, d});
        }
        std::vector<PointD> reference{{-bound, -bound}, {bound, -bound}, {bound, bound}, {-bound, bound}};
        for (const HalfPlane& h : planes) reference = clip(reference, h);
        const double expected = reference.size() >= 3 ? polygon_area(reference) : 0.0;
        const std::vector<PointD> result = half_plane_intersection(planes, bound);
        const double actual = result.size() >= 3 ? polygon_area(result) : 0.0;
        REQUIRE(actual == doctest::Approx(expected).epsilon(1e-7).scale(1.0));
        for (const PointD& v : result) {
            for (const HalfPlane& h : planes) REQUIRE(cross(h.d, v - h.p) >= -1e-6 * (1 + std::abs(h.d.x) + std::abs(h.d.y)) * bound);
        }
    }
}
