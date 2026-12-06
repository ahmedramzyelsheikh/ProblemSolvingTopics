#pragma once

#include <algorithm>
#include <cmath>
#include <optional>
#include <random>
#include <vector>

#include "geometry/half_plane_intersection.hpp"

namespace ps::geometry {

struct Circle {
    PointD c;
    double r = 0;

    bool contains(PointD p, double eps = 1e-7) const { return std::hypot(p.x - c.x, p.y - c.y) <= r + eps; }
};

// Intersection points of a circle with the infinite line through a and b (a ≠ b): 0, 1 (tangent) or 2 points.
inline std::vector<PointD> circle_line_intersection(const Circle& circle, PointD a, PointD b, double eps = 1e-9) {
    const PointD d = b - a;
    const double t = dot(circle.c - a, d) / dot(d, d);
    const PointD foot = a + d * t;  // projection of the centre on the line
    const double h2 = circle.r * circle.r - dot(circle.c - foot, circle.c - foot);
    if (h2 < -eps) return {};
    if (h2 <= eps) return {foot};
    const PointD offset = d * (std::sqrt(h2) / std::sqrt(dot(d, d)));
    return {foot - offset, foot + offset};
}

// Intersection points of two circles: 0, 1 (tangent) or 2 points; empty for identical circles.
inline std::vector<PointD> circle_circle_intersection(const Circle& a, const Circle& b, double eps = 1e-9) {
    const PointD d = b.c - a.c;
    const double dist2 = dot(d, d);
    if (dist2 < eps) return {};
    const double dist = std::sqrt(dist2);
    if (dist > a.r + b.r + eps || dist < std::abs(a.r - b.r) - eps) return {};
    // Distance from a.c to the common chord along the centre line.
    const double x = (dist2 + a.r * a.r - b.r * b.r) / (2 * dist);
    const double h2 = a.r * a.r - x * x;
    const PointD base = a.c + d * (x / dist);
    if (h2 <= eps) return {base};
    const PointD offset = PointD{-d.y, d.x} * (std::sqrt(h2) / dist);
    return {base + offset, base - offset};
}

// The circle through three non-collinear points.
inline std::optional<Circle> circumcircle(PointD a, PointD b, PointD c) {
    const PointD ab = b - a;
    const PointD ac = c - a;
    const double denominator = 2 * cross(ab, ac);
    if (std::abs(denominator) < 1e-12) return std::nullopt;
    const double ab2 = dot(ab, ab);
    const double ac2 = dot(ac, ac);
    const PointD centre = a + PointD{(ac.y * ab2 - ab.y * ac2) / denominator, (ab.x * ac2 - ac.x * ab2) / denominator};
    return Circle{centre, std::hypot(centre.x - a.x, centre.y - a.y)};
}

// Smallest circle containing every point: Welzl's algorithm, iterative, expected O(n) after shuffling.
inline Circle minimum_enclosing_circle(std::vector<PointD> points, unsigned seed = 12345) {
    std::shuffle(points.begin(), points.end(), std::mt19937(seed));
    const auto from_two = [](PointD a, PointD b) {
        const PointD centre{(a.x + b.x) / 2, (a.y + b.y) / 2};
        return Circle{centre, std::hypot(a.x - centre.x, a.y - centre.y)};
    };
    Circle circle{points.empty() ? PointD{} : points[0], 0};
    for (std::size_t i = 1; i < points.size(); ++i) {
        if (circle.contains(points[i])) continue;
        circle = {points[i], 0};  // points[i] is on the boundary
        for (std::size_t j = 0; j < i; ++j) {
            if (circle.contains(points[j])) continue;
            circle = from_two(points[i], points[j]);  // points[i] and points[j] are on the boundary
            for (std::size_t k = 0; k < j; ++k) {
                if (circle.contains(points[k])) continue;
                if (const auto through = circumcircle(points[i], points[j], points[k])) circle = *through;
            }
        }
    }
    return circle;
}

}
