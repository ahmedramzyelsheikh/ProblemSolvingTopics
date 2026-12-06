#pragma once

#include <algorithm>
#include <climits>
#include <utility>
#include <vector>

#include "geometry/point.hpp"

namespace ps::geometry {

// Closest pair of at least two points by divide and conquer, O(n log n): the squared distance and one pair.
// Halves are split by x; after both halves are solved, only points within the current best of the split line
// (the strip) can form a closer pair, and each needs to be compared with a constant number of strip neighbours.
inline std::pair<long long, std::pair<Point, Point>> closest_pair(std::vector<Point> points) {
    std::sort(points.begin(), points.end());
    long long best = LLONG_MAX;
    std::pair<Point, Point> pair{points[0], points[1]};
    std::vector<Point> buffer(points.size());
    const auto consider = [&](Point a, Point b) {
        const long long d = norm2(b - a);
        if (d < best) {
            best = d;
            pair = {a, b};
        }
    };
    const auto by_y = [](Point a, Point b) { return a.y < b.y; };
    // Solves points[low, high) and leaves that range sorted by y.
    const auto solve = [&](auto&& self, std::size_t low, std::size_t high) -> void {
        if (high - low <= 3) {
            for (std::size_t i = low; i < high; ++i) {
                for (std::size_t j = i + 1; j < high; ++j) consider(points[i], points[j]);
            }
            std::sort(points.begin() + static_cast<long>(low), points.begin() + static_cast<long>(high), by_y);
            return;
        }
        const std::size_t mid = (low + high) / 2;
        const long long split_x = points[mid].x;
        self(self, low, mid);
        self(self, mid, high);
        std::merge(points.begin() + static_cast<long>(low), points.begin() + static_cast<long>(mid), points.begin() + static_cast<long>(mid),
                   points.begin() + static_cast<long>(high), buffer.begin(), by_y);
        std::copy(buffer.begin(), buffer.begin() + static_cast<long>(high - low), points.begin() + static_cast<long>(low));
        std::size_t strip = 0;
        for (std::size_t i = low; i < high; ++i) {
            const long long dx = points[i].x - split_x;
            if (dx * dx >= best) continue;
            for (std::size_t k = strip; k-- > 0;) {
                const long long dy = points[i].y - buffer[k].y;
                if (dy * dy >= best) break;
                consider(points[i], buffer[k]);
            }
            buffer[strip++] = points[i];
        }
    };
    solve(solve, 0, points.size());
    return {best, pair};
}

}
