#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <random>

#include "geometry/segments.hpp"

using namespace ps::geometry;

namespace {

// Independent check: parametric equations solved with integer fractions.
bool parametric_intersect(Point a, Point b, Point c, Point d) {
    const Point r = b - a;
    const Point s = d - c;
    const long long denominator = cross(r, s);
    const long long t_numerator = cross(c - a, s);
    const long long u_numerator = cross(c - a, r);
    if (denominator != 0) {
        const auto inside = [&](long long numerator) {
            return denominator > 0 ? numerator >= 0 && numerator <= denominator : numerator <= 0 && numerator >= denominator;
        };
        return inside(t_numerator) && inside(u_numerator);
    }
    if (u_numerator != 0 || cross(c - a, s) != 0) return false;  // parallel, different lines
    // Collinear: project on the line direction (or check equality for points).
    if (r == Point{0, 0} && s == Point{0, 0}) return a == c;
    const Point axis = r == Point{0, 0} ? s : r;
    long long lo1 = dot(a, axis);
    long long hi1 = dot(b, axis);
    long long lo2 = dot(c, axis);
    long long hi2 = dot(d, axis);
    if (lo1 > hi1) std::swap(lo1, hi1);
    if (lo2 > hi2) std::swap(lo2, hi2);
    return std::max(lo1, lo2) <= std::min(hi1, hi2);
}

Point random_point(std::mt19937_64& rng, int range) {
    return {static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range,
            static_cast<long long>(rng() % static_cast<unsigned>(2 * range + 1)) - range};
}

}

TEST_CASE("segment intersection examples") {
    CHECK(segments_intersect({0, 0}, {4, 4}, {0, 4}, {4, 0}));
    CHECK(segments_intersect({0, 0}, {2, 2}, {2, 2}, {3, 0}));
    CHECK_FALSE(segments_intersect({0, 0}, {1, 1}, {2, 2}, {3, 3}));
    CHECK(segments_intersect({0, 0}, {2, 2}, {1, 1}, {3, 3}));
    const auto p = intersection_point({0, 0}, {4, 4}, {0, 4}, {4, 0});
    REQUIRE(p.has_value());
    CHECK(p->first == doctest::Approx(2.0));
    CHECK(p->second == doctest::Approx(2.0));
    const auto overlap = collinear_overlap({0, 0}, {4, 4}, {6, 6}, {2, 2});
    REQUIRE(overlap.has_value());
    CHECK(overlap->first == Point{2, 2});
    CHECK(overlap->second == Point{4, 4});
    CHECK(distance_to_segment({5, 3}, {0, 0}, {4, 0}) == doctest::Approx(std::sqrt(10.0)));
}

TEST_CASE("intersection test, point and overlap agree with a parametric solution") {
    std::mt19937_64 rng(12101);
    for (int iteration = 0; iteration < 50000; ++iteration) {
        const int range = iteration % 2 == 0 ? 3 : 1000;
        const Point a = random_point(rng, range);
        const Point b = random_point(rng, range);
        const Point c = random_point(rng, range);
        const Point d = random_point(rng, range);
        const bool expected = parametric_intersect(a, b, c, d);
        REQUIRE(segments_intersect(a, b, c, d) == expected);
        const auto p = intersection_point(a, b, c, d);
        REQUIRE(p.has_value() == (expected && cross(b - a, d - c) != 0));
        if (p) {
            const double scale = std::max(1.0, static_cast<double>(range));
            const auto distance_to = [&](Point u, Point v) {
                return std::abs((static_cast<double>(v.x) - u.x) * (p->second - u.y) - (static_cast<double>(v.y) - u.y) * (p->first - u.x)) /
                       std::max(1e-9, std::hypot(static_cast<double>(v.x - u.x), static_cast<double>(v.y - u.y)));
            };
            REQUIRE(distance_to(a, b) < 1e-6 * scale);
            REQUIRE(distance_to(c, d) < 1e-6 * scale);
        }
        const auto overlap = collinear_overlap(a, b, c, d);
        if (overlap) {
            REQUIRE(expected);
            REQUIRE(on_segment(overlap->first, a, b));
            REQUIRE(on_segment(overlap->second, c, d));
        }
    }
}

TEST_CASE("segment distance matches dense sampling") {
    std::mt19937_64 rng(12102);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const Point a = random_point(rng, 20);
        const Point b = random_point(rng, 20);
        const Point c = random_point(rng, 20);
        const Point d = random_point(rng, 20);
        double sampled = 1e18;
        for (int i = 0; i <= 200; ++i) {
            const double t = i / 200.0;
            const double x = static_cast<double>(a.x) + t * static_cast<double>(b.x - a.x);
            const double y = static_cast<double>(a.y) + t * static_cast<double>(b.y - a.y);
            for (int j = 0; j <= 200; ++j) {
                const double u = j / 200.0;
                sampled = std::min(sampled, std::hypot(x - (static_cast<double>(c.x) + u * static_cast<double>(d.x - c.x)),
                                                       y - (static_cast<double>(c.y) + u * static_cast<double>(d.y - c.y))));
            }
        }
        const double exact = segment_distance(a, b, c, d);
        REQUIRE(exact <= sampled + 1e-9);
        REQUIRE(sampled - exact < 0.3);
    }
}
