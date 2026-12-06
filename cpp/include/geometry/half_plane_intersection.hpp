#pragma once

#include <algorithm>
#include <cmath>
#include <deque>
#include <vector>

namespace ps::geometry {

struct PointD {
    double x = 0;
    double y = 0;

    PointD operator+(PointD o) const { return {x + o.x, y + o.y}; }
    PointD operator-(PointD o) const { return {x - o.x, y - o.y}; }
    PointD operator*(double k) const { return {x * k, y * k}; }
};

inline double cross(PointD a, PointD b) { return a.x * b.y - a.y * b.x; }
inline double dot(PointD a, PointD b) { return a.x * b.x + a.y * b.y; }

// The half-plane to the left of the directed line through p with direction d: { r : cross(d, r − p) ≥ 0 }.
struct HalfPlane {
    PointD p;
    PointD d;

    static constexpr double kEps = 1e-9;

    bool out(PointD r) const { return cross(d, r - p) < -kEps; }
    double angle() const { return std::atan2(d.y, d.x); }
};

inline PointD line_intersection(const HalfPlane& a, const HalfPlane& b) {
    const double t = cross(b.p - a.p, b.d) / cross(a.d, b.d);
    return a.p + a.d * t;
}

inline double polygon_area(const std::vector<PointD>& polygon);

// Intersection of half-planes, clipped to the box [−bound, bound]², O(n log n).
// Returns the vertices of the convex region counter-clockwise; empty if the region is empty or degenerate.
inline std::vector<PointD> half_plane_intersection(std::vector<HalfPlane> planes, double bound = 1e9) {
    const PointD corners[4] = {{-bound, -bound}, {bound, -bound}, {bound, bound}, {-bound, bound}};
    for (int i = 0; i < 4; ++i) planes.push_back({corners[i], corners[(i + 1) % 4] - corners[i]});
    std::sort(planes.begin(), planes.end(), [](const HalfPlane& a, const HalfPlane& b) { return a.angle() < b.angle(); });
    std::deque<HalfPlane> dq;
    for (const HalfPlane& h : planes) {
        while (dq.size() > 1 && h.out(line_intersection(dq[dq.size() - 1], dq[dq.size() - 2]))) dq.pop_back();
        while (dq.size() > 1 && h.out(line_intersection(dq[0], dq[1]))) dq.pop_front();
        if (!dq.empty() && std::abs(cross(h.d, dq.back().d)) < HalfPlane::kEps) {
            if (dot(h.d, dq.back().d) < 0) return {};  // opposite parallel planes: the region is empty or a line
            if (h.out(dq.back().p)) dq.pop_back();     // same direction: keep the stricter one
            else continue;
        }
        dq.push_back(h);
    }
    while (dq.size() > 2 && dq[0].out(line_intersection(dq[dq.size() - 1], dq[dq.size() - 2]))) dq.pop_back();
    while (dq.size() > 2 && dq[dq.size() - 1].out(line_intersection(dq[0], dq[1]))) dq.pop_front();
    if (dq.size() < 3) return {};
    std::vector<PointD> polygon;
    for (std::size_t i = 0; i < dq.size(); ++i) polygon.push_back(line_intersection(dq[i], dq[(i + 1) % dq.size()]));
    if (polygon_area(polygon) < HalfPlane::kEps) return {};  // a point or a segment: degenerate
    return polygon;
}

inline double polygon_area(const std::vector<PointD>& polygon) {
    double twice = 0;
    for (std::size_t i = 0; i < polygon.size(); ++i) twice += cross(polygon[i], polygon[(i + 1) % polygon.size()]);
    return std::abs(twice) / 2.0;
}

}
