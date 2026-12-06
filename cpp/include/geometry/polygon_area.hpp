#pragma once

#include <cstdlib>
#include <numeric>
#include <utility>
#include <vector>

#include "geometry/point.hpp"

namespace ps::geometry {

// Shoelace formula: twice the signed area (positive for counter-clockwise vertex order).
inline long long twice_signed_area(const std::vector<Point>& polygon) {
    long long total = 0;
    const std::size_t n = polygon.size();
    for (std::size_t i = 0; i < n; ++i) total += cross(polygon[i], polygon[(i + 1) % n]);
    return total;
}

inline double area(const std::vector<Point>& polygon) { return std::llabs(twice_signed_area(polygon)) / 2.0; }

// Lattice points on the boundary: every edge (dx, dy) contributes gcd(|dx|, |dy|).
inline long long boundary_lattice_points(const std::vector<Point>& polygon) {
    long long total = 0;
    const std::size_t n = polygon.size();
    for (std::size_t i = 0; i < n; ++i) {
        const Point d = polygon[(i + 1) % n] - polygon[i];
        total += std::gcd(std::llabs(d.x), std::llabs(d.y));
    }
    return total;
}

// Pick's theorem for a simple lattice polygon: A = I + B/2 − 1, so I = (2A − B + 2) / 2.
inline long long interior_lattice_points(const std::vector<Point>& polygon) {
    return (std::llabs(twice_signed_area(polygon)) - boundary_lattice_points(polygon) + 2) / 2;
}

// Centroid (centre of mass) of a simple polygon with non-zero area.
inline std::pair<double, double> centroid(const std::vector<Point>& polygon) {
    double cx = 0;
    double cy = 0;
    const std::size_t n = polygon.size();
    for (std::size_t i = 0; i < n; ++i) {
        const Point p = polygon[i];
        const Point q = polygon[(i + 1) % n];
        const double c = static_cast<double>(cross(p, q));
        cx += static_cast<double>(p.x + q.x) * c;
        cy += static_cast<double>(p.y + q.y) * c;
    }
    const double six_area = 3.0 * static_cast<double>(twice_signed_area(polygon));
    return {cx / six_area, cy / six_area};
}

}
