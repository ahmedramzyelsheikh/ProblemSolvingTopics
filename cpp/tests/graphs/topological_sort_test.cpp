#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <optional>
#include <random>
#include <vector>

#include "graph_test_support.hpp"
#include "graphs/topological_sort.hpp"

using namespace ps::graphs;

namespace {

bool respects(const Graph& g, const std::vector<int>& order) {
    std::vector<int> position(g.size());
    for (std::size_t i = 0; i < order.size(); ++i) position[static_cast<std::size_t>(order[i])] = static_cast<int>(i);
    for (std::size_t u = 0; u < g.size(); ++u)
        for (int v : g[u])
            if (position[u] >= position[static_cast<std::size_t>(v)]) return false;
    return order.size() == g.size();
}

}

TEST_CASE("topological orders and cycle rejection") {
    const auto dag = from_edges(6, {{5, 2}, {5, 0}, {4, 0}, {4, 1}, {2, 3}, {3, 1}}, true);
    CHECK(smallest_topological_order(dag) == std::vector<int>{4, 5, 0, 2, 3, 1});
    CHECK(respects(dag, *kahn_topological_order(dag)));
    CHECK(respects(dag, *dfs_topological_order(dag)));
    const auto cyclic = from_edges(3, {{0, 1}, {1, 2}, {2, 1}}, true);
    CHECK_FALSE(kahn_topological_order(cyclic).has_value());
    CHECK_FALSE(dfs_topological_order(cyclic).has_value());
    CHECK_FALSE(smallest_topological_order(from_edges(1, {{0, 0}}, true)).has_value());
    std::mt19937_64 rng(506);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 8);
        auto g = from_edges(n, testing::random_edges(n, static_cast<int>(rng() % 12), rng), true);
        const auto d = testing::floyd_warshall(g);
        bool cyclic_graph = false;
        for (int u = 0; u < n; ++u)
            for (int v : g[static_cast<std::size_t>(u)])
                if (d[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)] != -1) cyclic_graph = true;
        const auto kahn = kahn_topological_order(g);
        const auto dfs = dfs_topological_order(g);
        const auto smallest = smallest_topological_order(g);
        REQUIRE(kahn.has_value() == !cyclic_graph);
        REQUIRE(dfs.has_value() == !cyclic_graph);
        REQUIRE(smallest.has_value() == !cyclic_graph);
        if (cyclic_graph) continue;
        REQUIRE(respects(g, *kahn));
        REQUIRE(respects(g, *dfs));
        std::vector<int> permutation(static_cast<std::size_t>(n));
        std::iota(permutation.begin(), permutation.end(), 0);
        std::optional<std::vector<int>> first;
        do {
            if (respects(g, permutation)) {
                first = permutation;
                break;
            }
        } while (std::next_permutation(permutation.begin(), permutation.end()));
        REQUIRE(smallest == first);
    }
}
