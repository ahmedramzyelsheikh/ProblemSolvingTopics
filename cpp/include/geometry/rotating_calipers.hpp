#pragma once

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "geometry/convex_hull.hpp"
#include "geometry/point.hpp"

namespace ps::geometry {

// Farthest pair of points (the diameter): the squared distance and one pair. Hull + rotating calipers, O(n log n).
inline std::pair<long long, std::pair<Point, Point>> farthest_pair(const std::vector<Point>& points) {
    const std::vector<Point> hull = convex_hull(points);
    const int h = static_cast<int>(hull.size());
    if (h == 1) return {0, {hull[0], hull[0]}};
    if (h == 2) return {norm2(hull[1] - hull[0]), {hull[0], hull[1]}};
    long long best = -1;
    std::pair<Point, Point> pair;
    const auto consider = [&](Point a, Point b) {
        if (norm2(b - a) > best) {
            best = norm2(b - a);
            pair = {a, b};
        }
    };
    // For every edge (i, i + 1), j is the vertex farthest from it: advance j while the triangle area still grows.
    for (int i = 0, j = 1; i < h; ++i) {
        const int next = (i + 1) % h;
        while (cross(hull[next] - hull[i], hull[(j + 1) % h] - hull[j]) > 0) j = (j + 1) % h;
        consider(hull[i], hull[j]);
        consider(hull[next], hull[j]);
    }
    return {best, pair};
}

// Width: the smallest distance between two parallel lines enclosing all points (0 for collinear input).
// The optimum has one line flush with a hull edge; the calipers give its antipodal vertex in O(1) amortised.
inline double width(const std::vector<Point>& points) {
    const std::vector<Point> hull = convex_hull(points);
    const int h = static_cast<int>(hull.size());
    if (h <= 2) return 0.0;
    double best = 1e300;
    for (int i = 0, j = 1; i < h; ++i) {
        const int next = (i + 1) % h;
        while (cross(hull[next] - hull[i], hull[(j + 1) % h] - hull[j]) > 0) j = (j + 1) % h;
        const double height = static_cast<double>(cross(hull[i], hull[next], hull[j])) / std::sqrt(static_cast<double>(norm2(hull[next] - hull[i])));
        best = std::min(best, height);
    }
    return best;
}

}
