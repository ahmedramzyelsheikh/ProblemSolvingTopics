#include <doctest/doctest.h>

#include <cmath>
#include <random>
#include <vector>

#include "geometry/circles.hpp"

using namespace ps::geometry;

namespace {

double distance(PointD a, PointD b) { return std::hypot(a.x - b.x, a.y - b.y); }

double distance_to_line(PointD p, PointD a, PointD b) { return std::abs(cross(b - a, p - a)) / distance(a, b); }

PointD random_point(std::mt19937_64& rng, int range) {
    return {static_cast<double>(static_cast<int>(rng() % static_cast<unsigned>(2 * range + 1)) - range),
            static_cast<double>(static_cast<int>(rng() % static_cast<unsigned>(2 * range + 1)) - range)};
}

}

TEST_CASE("circle intersections and circumcircle on exact examples") {
    const Circle unit{{0, 0}, 5};
    CHECK(circle_line_intersection(unit, {-10, 3}, {10, 3}).size() == 2);
    CHECK(circle_line_intersection(unit, {-10, 5}, {10, 5}).size() == 1);
    CHECK(circle_line_intersection(unit, {-10, 6}, {10, 6}).empty());
    const auto points = circle_circle_intersection(unit, {{8, 0}, 5});
    REQUIRE(points.size() == 2);
    CHECK(points[0].x == doctest::Approx(4.0));
    CHECK(std::abs(points[0].y) == doctest::Approx(3.0));
    CHECK(circle_circle_intersection(unit, {{10, 0}, 5}).size() == 1);
    CHECK(circle_circle_intersection(unit, {{11, 0}, 5}).empty());
    CHECK(circle_circle_intersection(unit, {{1, 0}, 1}).empty());
    const auto c = circumcircle({0, 0}, {4, 0}, {0, 3});
    REQUIRE(c.has_value());
    CHECK(c->c.x == doctest::Approx(2.0));
    CHECK(c->c.y == doctest::Approx(1.5));
    CHECK(c->r == doctest::Approx(2.5));
    CHECK_FALSE(circumcircle({0, 0}, {1, 1}, {2, 2}).has_value());
}

TEST_CASE("random circle intersections lie on both curves") {
    std::mt19937_64 rng(12801);
    for (int iteration = 0; iteration < 2000; ++iteration) {
        const Circle a{random_point(rng, 10), 1.0 + static_cast<double>(rng() % 8)};
        const PointD p = random_point(rng, 10);
        PointD q = random_point(rng, 10);
        if (q.x == p.x && q.y == p.y) q.x += 1;
        const double d = distance_to_line(a.c, p, q);
        const auto line_points = circle_line_intersection(a, p, q);
        if (d < a.r - 1e-6) REQUIRE(line_points.size() == 2);
        if (d > a.r + 1e-6) REQUIRE(line_points.empty());
        for (const PointD& x : line_points) {
            REQUIRE(distance(x, a.c) == doctest::Approx(a.r).epsilon(1e-6));
            REQUIRE(distance_to_line(x, p, q) < 1e-6);
        }
        const Circle b{random_point(rng, 10), 1.0 + static_cast<double>(rng() % 8)};
        const double centres = distance(a.c, b.c);
        const auto circle_points = circle_circle_intersection(a, b);
        if (centres > 1e-9 && centres < a.r + b.r - 1e-6 && centres > std::abs(a.r - b.r) + 1e-6) REQUIRE(circle_points.size() == 2);
        if (centres > a.r + b.r + 1e-6 || centres < std::abs(a.r - b.r) - 1e-6) REQUIRE(circle_points.empty());
        for (const PointD& x : circle_points) {
            REQUIRE(distance(x, a.c) == doctest::Approx(a.r).epsilon(1e-6));
            REQUIRE(distance(x, b.c) == doctest::Approx(b.r).epsilon(1e-6));
        }
    }
}

TEST_CASE("minimum enclosing circle matches trying every pair and triple") {
    std::mt19937_64 rng(12802);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<PointD> points(1 + rng() % 12);
        for (auto& p : points) p = random_point(rng, iteration % 2 ? 1000 : 5);
        double best = points.size() == 1 ? 0.0 : 1e300;
        const auto try_circle = [&](const Circle& c) {
            for (const PointD& p : points) {
                if (!c.contains(p, 1e-6)) return;
            }
            best = std::min(best, c.r);
        };
        for (std::size_t i = 0; i < points.size(); ++i) {
            for (std::size_t j = i + 1; j < points.size(); ++j) {
                try_circle({{(points[i].x + points[j].x) / 2, (points[i].y + points[j].y) / 2}, distance(points[i], points[j]) / 2});
                for (std::size_t k = j + 1; k < points.size(); ++k) {
                    if (const auto c = circumcircle(points[i], points[j], points[k])) try_circle(*c);
                }
            }
        }
        if (best == 1e300) best = 0;  // all points identical
        const Circle mec = minimum_enclosing_circle(points);
        REQUIRE(mec.r == doctest::Approx(best).epsilon(1e-9).scale(1.0));
        for (const PointD& p : points) REQUIRE(mec.contains(p, 1e-6));
    }
}
