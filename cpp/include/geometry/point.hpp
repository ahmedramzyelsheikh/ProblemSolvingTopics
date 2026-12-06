#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

namespace ps::geometry {

// Integer point / vector. With coordinates up to 1e9, cross and dot products fit in 64 bits.
struct Point {
    long long x = 0;
    long long y = 0;

    Point operator+(Point o) const { return {x + o.x, y + o.y}; }
    Point operator-(Point o) const { return {x - o.x, y - o.y}; }
    Point operator*(long long k) const { return {x * k, y * k}; }
    bool operator==(const Point&) const = default;
    bool operator<(const Point& o) const { return x != o.x ? x < o.x : y < o.y; }
};

inline long long dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }

// z-component of a × b: positive when b is counter-clockwise from a.
inline long long cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }

// cross(b − a, c − a): twice the signed area of triangle abc.
inline long long cross(Point a, Point b, Point c) { return cross(b - a, c - a); }

inline long long norm2(Point a) { return dot(a, a); }

// 1 if a → b → c turns left (counter-clockwise), −1 if right, 0 if collinear.
inline int orientation(Point a, Point b, Point c) {
    const long long value = cross(a, b, c);
    return (value > 0) - (value < 0);
}

// Sorts points by their argument atan2(y, x) in (−π, π]; the origin counts as argument 0.
// Exact: halves of the plane first, then cross products — no floating point.
inline void sort_by_argument(std::vector<Point>& points) {
    const auto group = [](Point p) {
        if (p.y < 0) return 0;
        if (p.y == 0 && p.x >= 0) return 1;
        if (p.y > 0) return 2;
        return 3;
    };
    std::stable_sort(points.begin(), points.end(), [&](Point a, Point b) {
        const int ga = group(a);
        const int gb = group(b);
        if (ga != gb) return ga < gb;
        return cross(a, b) > 0;
    });
}

// Distance from p to the infinite line through a and b (a ≠ b).
inline double distance_to_line(Point p, Point a, Point b) {
    return std::abs(static_cast<double>(cross(a, b, p))) / std::sqrt(static_cast<double>(norm2(b - a)));
}

}
