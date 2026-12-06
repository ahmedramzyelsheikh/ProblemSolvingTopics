#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "geometry/closest_pair.hpp"

using namespace ps::geometry;

TEST_CASE("closest pair of a small set") {
    const auto [d2, pair] = closest_pair({{0, 0}, {10, 10}, {3, 4}, {7, 7}, {20, 0}});
    CHECK(d2 == 18);
    CHECK(norm2(pair.second - pair.first) == 18);
    CHECK(closest_pair({{5, 5}, {1, 2}, {5, 5}}).first == 0);
}

TEST_CASE("closest pair matches all pairs") {
    std::mt19937_64 rng(12601);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const long long range = iteration % 3 == 0 ? 5 : (iteration % 3 == 1 ? 1000 : 1'000'000'000);
        std::vector<Point> points(2 + rng() % 200);
        for (auto& p : points) {
            p = {static_cast<long long>(rng() % static_cast<unsigned long long>(2 * range + 1)) - range,
                 static_cast<long long>(rng() % static_cast<unsigned long long>(2 * range + 1)) - range};
        }
        long long best = LLONG_MAX;
        for (std::size_t i = 0; i < points.size(); ++i) {
            for (std::size_t j = i + 1; j < points.size(); ++j) best = std::min(best, norm2(points[j] - points[i]));
        }
        const auto [d2, pair] = closest_pair(points);
        REQUIRE(d2 == best);
        REQUIRE(norm2(pair.second - pair.first) == best);
    }
}
