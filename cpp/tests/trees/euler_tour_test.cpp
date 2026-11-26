#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "tree_test_support.hpp"
#include "trees/euler_tour.hpp"

using namespace ps::trees;

TEST_CASE("entry and exit times flatten every subtree into a range") {
    const auto adjacency = adjacency_from_edges(6, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}});
    const auto tour = euler_tour(adjacency, 0);
    CHECK(tour.order == std::vector<int>{0, 1, 3, 4, 2, 5});
    CHECK(tour.tin == std::vector<int>{0, 1, 4, 2, 3, 5});
    CHECK(tour.tout == std::vector<int>{5, 3, 5, 2, 3, 5});
    CHECK(is_ancestor(tour, 1, 4));
    CHECK_FALSE(is_ancestor(tour, 1, 5));
    CHECK(subtree_sums(tour, {1, 2, 3, 4, 5, 6}) == std::vector<long long>{21, 11, 9, 4, 5, 6});
    CHECK(euler_walk(adjacency, 0) == std::vector<int>{0, 1, 3, 1, 4, 1, 0, 2, 5, 2, 0});
    std::mt19937_64 rng(431);
    for (int iteration = 0; iteration < 150; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        const auto adj = adjacency_from_edges(n, testing::random_tree_edges(n, rng));
        const int root = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto t = euler_tour(adj, root);
        const auto distance = testing::all_pairs_distances(adj);
        std::vector<long long> value(static_cast<std::size_t>(n));
        for (auto& x : value) x = static_cast<long long>(rng() % 1000);
        const auto sums = subtree_sums(t, value);
        for (int u = 0; u < n; ++u) {
            long long expected = 0;
            for (int v = 0; v < n; ++v) {
                const auto su = static_cast<std::size_t>(u);
                const auto sv = static_cast<std::size_t>(v);
                const auto sr = static_cast<std::size_t>(root);
                const bool ancestor = distance[sr][sv] == distance[sr][su] + distance[su][sv];
                REQUIRE(is_ancestor(t, u, v) == ancestor);
                if (ancestor) expected += value[sv];
            }
            REQUIRE(sums[static_cast<std::size_t>(u)] == expected);
        }
        const auto walk = euler_walk(adj, root);
        REQUIRE(walk.size() == static_cast<std::size_t>(2 * n - 1));
        for (std::size_t i = 1; i < walk.size(); ++i)
            REQUIRE(distance[static_cast<std::size_t>(walk[i - 1])][static_cast<std::size_t>(walk[i])] == 1);
    }
}
