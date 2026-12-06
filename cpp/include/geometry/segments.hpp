#pragma once

#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>

#include "geometry/point.hpp"

namespace ps::geometry {

// Is p on the closed segment ab?
inline bool on_segment(Point p, Point a, Point b) {
    return cross(a, b, p) == 0 && std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) && std::min(a.y, b.y) <= p.y &&
           p.y <= std::max(a.y, b.y);
}

// Do the closed segments ab and cd share at least one point? Exact for integer coordinates.
inline bool segments_intersect(Point a, Point b, Point c, Point d) {
    const int o1 = orientation(a, b, c);
    const int o2 = orientation(a, b, d);
    const int o3 = orientation(c, d, a);
    const int o4 = orientation(c, d, b);
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;  // proper crossing
    return on_segment(c, a, b) || on_segment(d, a, b) || on_segment(a, c, d) || on_segment(b, c, d);
}

// The single intersection point of segments ab and cd, if they meet in exactly one point and are not parallel.
// (Collinear overlaps are reported by collinear_overlap.)
inline std::optional<std::pair<double, double>> intersection_point(Point a, Point b, Point c, Point d) {
    const long long denominator = cross(b - a, d - c);
    if (denominator == 0 || !segments_intersect(a, b, c, d)) return std::nullopt;
    const double t = static_cast<double>(cross(c - a, d - c)) / static_cast<double>(denominator);
    return std::pair<double, double>{static_cast<double>(a.x) + t * static_cast<double>(b.x - a.x),
                                     static_cast<double>(a.y) + t * static_cast<double>(b.y - a.y)};
}

// The common part of two collinear segments, as a (possibly degenerate) segment, or nullopt.
inline std::optional<std::pair<Point, Point>> collinear_overlap(Point a, Point b, Point c, Point d) {
    if (cross(a, b, c) != 0 || cross(a, b, d) != 0 || cross(c, d, a) != 0 || cross(c, d, b) != 0) return std::nullopt;
    if (b < a) std::swap(a, b);
    if (d < c) std::swap(c, d);
    const Point from = std::max(a, c);
    const Point to = std::min(b, d);
    if (to < from) return std::nullopt;
    return std::pair<Point, Point>{from, to};
}

// Distance from p to the closed segment ab.
inline double distance_to_segment(Point p, Point a, Point b) {
    if (a == b || dot(p - a, b - a) <= 0) return std::sqrt(static_cast<double>(norm2(p - a)));
    if (dot(p - b, a - b) <= 0) return std::sqrt(static_cast<double>(norm2(p - b)));
    return distance_to_line(p, a, b);
}

// Distance between the closed segments ab and cd.
inline double segment_distance(Point a, Point b, Point c, Point d) {
    if (segments_intersect(a, b, c, d)) return 0.0;
    return std::min({distance_to_segment(a, c, d), distance_to_segment(b, c, d), distance_to_segment(c, a, b), distance_to_segment(d, a, b)});
}

}
