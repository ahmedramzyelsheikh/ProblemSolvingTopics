#pragma once

#include <utility>
#include <vector>

#include "geometry/point.hpp"
#include "geometry/segments.hpp"

namespace ps::geometry {

enum class Location { kOutside = -1, kBoundary = 0, kInside = 1 };

// Crossing number (ray casting to the right), exact for integer coordinates, O(n), any simple polygon.
// An edge counts when it crosses the horizontal line through p with one endpoint strictly above it.
inline Location locate(const std::vector<Point>& polygon, Point p) {
    bool inside = false;
    const std::size_t n = polygon.size();
    for (std::size_t i = 0; i < n; ++i) {
        const Point a = polygon[i];
        const Point b = polygon[(i + 1) % n];
        if (on_segment(p, a, b)) return Location::kBoundary;
        if ((a.y > p.y) != (b.y > p.y) && (cross(a, b, p) > 0) == (b.y > a.y)) inside = !inside;
    }
    return inside ? Location::kInside : Location::kOutside;
}

// Winding number of the closed polyline around p (p not on it): how many times it turns counter-clockwise around p.
inline int winding_number(const std::vector<Point>& polygon, Point p) {
    int winding = 0;
    const std::size_t n = polygon.size();
    for (std::size_t i = 0; i < n; ++i) {
        const Point a = polygon[i];
        const Point b = polygon[(i + 1) % n];
        if (a.y <= p.y) {
            if (b.y > p.y && cross(a, b, p) > 0) ++winding;
        } else if (b.y <= p.y && cross(a, b, p) < 0) {
            --winding;
        }
    }
    return winding;
}

// O(log n) location in a strictly convex polygon given counter-clockwise (no three consecutive vertices collinear):
// binary search the fan of triangles around vertex 0.
class ConvexPolygonLocator {
public:
    explicit ConvexPolygonLocator(std::vector<Point> polygon) : polygon_(std::move(polygon)) {}

    Location locate(Point q) const {
        const std::vector<Point>& p = polygon_;
        const int n = static_cast<int>(p.size());
        if (n == 1) return q == p[0] ? Location::kBoundary : Location::kOutside;
        if (n == 2) return on_segment(q, p[0], p[1]) ? Location::kBoundary : Location::kOutside;
        const long long first = cross(p[0], p[1], q);
        const long long last = cross(p[0], p[n - 1], q);
        if (first == 0) return on_segment(q, p[0], p[1]) ? Location::kBoundary : Location::kOutside;
        if (last == 0) return on_segment(q, p[0], p[n - 1]) ? Location::kBoundary : Location::kOutside;
        if (first < 0 || last > 0) return Location::kOutside;
        int low = 1;
        int high = n - 1;  // cross(p0, p[low], q) > 0, cross(p0, p[high], q) < 0
        while (high - low > 1) {
            const int mid = (low + high) / 2;
            if (cross(p[0], p[mid], q) > 0) low = mid;
            else high = mid;
        }
        const long long side = cross(p[low], p[low + 1], q);
        if (side > 0) return Location::kInside;
        return side == 0 ? Location::kBoundary : Location::kOutside;
    }

private:
    std::vector<Point> polygon_;
};

}
