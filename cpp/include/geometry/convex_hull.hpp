#pragma once

#include <algorithm>
#include <vector>

#include "geometry/point.hpp"

namespace ps::geometry {

// Andrew's monotone chain, O(n log n). Returns the hull counter-clockwise, starting at the lowest-leftmost point.
// keep_collinear = false: only the corners; true: every input point on the hull boundary.
inline std::vector<Point> convex_hull(std::vector<Point> points, bool keep_collinear = false) {
    std::sort(points.begin(), points.end());
    points.erase(std::unique(points.begin(), points.end()), points.end());
    const int n = static_cast<int>(points.size());
    if (n <= 2) return points;
    bool all_collinear = true;
    for (int i = 2; i < n && all_collinear; ++i) all_collinear = cross(points[0], points[1], points[i]) == 0;
    if (all_collinear) return keep_collinear ? points : std::vector<Point>{points.front(), points.back()};

    // Pop while the last turn is clockwise (or straight, when collinear points are dropped).
    const auto bad = [&](Point a, Point b, Point c) {
        const long long turn = cross(a, b, c);
        return keep_collinear ? turn < 0 : turn <= 0;
    };
    std::vector<Point> hull;
    for (int i = 0; i < n; ++i) {
        while (hull.size() >= 2 && bad(hull[hull.size() - 2], hull.back(), points[i])) hull.pop_back();
        hull.push_back(points[i]);
    }
    const std::size_t lower = hull.size();
    for (int i = n - 2; i >= 0; --i) {
        while (hull.size() > lower && bad(hull[hull.size() - 2], hull.back(), points[i])) hull.pop_back();
        hull.push_back(points[i]);
    }
    hull.pop_back();  // the first point again
    return hull;
}

}
