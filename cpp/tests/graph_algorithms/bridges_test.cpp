#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "connectivity_test_support.hpp"
#include "graph_algorithms/bridges.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("bridges and articulation points match removal brute force") {
    const EdgeList edges{{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 5}, {5, 3}, {5, 6}};
    const auto found = bridges_and_articulation_points(7, edges);
    CHECK(found.bridges == std::vector<int>{3, 7});
    CHECK(found.articulation_points == std::vector<int>{1, 3, 5});
    const auto parallel = bridges_and_articulation_points(2, {{0, 1}, {1, 0}});
    CHECK(parallel.bridges.empty());
    std::mt19937_64 rng(613);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 10);
        const auto random = testing::random_edge_list(n, static_cast<int>(rng() % 14), rng);
        const auto result = bridges_and_articulation_points(n, random);
        const int base = testing::count_components(n, testing::reach(n, random, false));
        std::vector<int> bridges;
        for (int id = 0; id < static_cast<int>(random.size()); ++id)
            if (testing::count_components(n, testing::reach(n, random, false, id)) > base) bridges.push_back(id);
        REQUIRE(result.bridges == bridges);
        std::vector<int> cuts;
        for (int v = 0; v < n; ++v) {
            const auto r = testing::reach(n, random, false, -1, v);
            const bool isolated = [&] {
                for (const auto& [a, b] : random)
                    if ((a == v) != (b == v)) return false;
                return true;
            }();
            if (testing::count_components(n, r, v) > base - (isolated ? 1 : 0)) cuts.push_back(v);
        }
        REQUIRE(result.articulation_points == cuts);
    }
}
