#include <doctest/doctest.h>

#include <array>
#include <random>
#include <vector>

#include "advanced_techniques/cdq.hpp"

using namespace ps::advanced_techniques;

TEST_CASE("3D dominance counting matches all pairs") {
    CHECK(count_dominated({{1, 1, 1}, {2, 2, 2}, {1, 3, 1}, {2, 2, 2}}) == std::vector<long long>{0, 2, 1, 2});
    CHECK(count_dominated({}).empty());
    std::mt19937_64 rng(14101);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int range = 1 + static_cast<int>(rng() % 6);
        std::vector<std::array<long long, 3>> points(1 + rng() % 60);
        for (auto& p : points) {
            for (auto& x : p) x = static_cast<long long>(rng() % static_cast<unsigned>(range));
        }
        const std::vector<long long> result = count_dominated(points);
        for (std::size_t i = 0; i < points.size(); ++i) {
            long long expected = 0;
            for (std::size_t j = 0; j < points.size(); ++j) {
                if (j != i && points[j][0] <= points[i][0] && points[j][1] <= points[i][1] && points[j][2] <= points[i][2]) ++expected;
            }
            REQUIRE(result[i] == expected);
        }
    }
}
