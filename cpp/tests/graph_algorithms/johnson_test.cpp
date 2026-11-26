#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "graph_algorithms/floyd_warshall.hpp"
#include "graph_algorithms/johnson.hpp"
#include "weighted_test_support.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("Johnson matches Floyd-Warshall and rejects negative cycles") {
    const std::vector<WeightedEdge> edges{{0, 1, -2}, {1, 2, 3}, {0, 2, 2}, {2, 0, 1}};
    const auto potentials = johnson_potentials(3, edges);
    REQUIRE(potentials.has_value());
    for (const auto& e : edges) CHECK(e.weight + (*potentials)[static_cast<std::size_t>(e.from)] - (*potentials)[static_cast<std::size_t>(e.to)] >= 0);
    CHECK(johnson(3, edges).value()[2][1] == -1);
    CHECK_FALSE(johnson(2, {{0, 1, -3}, {1, 0, 2}}).has_value());
    std::mt19937_64 rng(604);
    int compared = 0;
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 10);
        const auto random = testing::random_weighted_edges(n, static_cast<int>(rng() % 20), -3, 12, rng);
        const auto expected = floyd_warshall(n, random);
        bool negative = false;
        for (const auto& row : expected.distance)
            for (long long x : row) negative = negative || x == kNegativeInfinity;
        const auto got = johnson(n, random);
        REQUIRE(got.has_value() == !negative);
        if (!got) continue;
        REQUIRE(*got == expected.distance);
        ++compared;
    }
    CHECK(compared > 100);
}
