#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "graph_test_support.hpp"
#include "graphs/cycle_detection.hpp"
#include "graphs/dfs.hpp"

using namespace ps::graphs;

TEST_CASE("directed cycles are found exactly when they exist") {
    CHECK(find_directed_cycle(from_edges(3, {{0, 1}, {1, 2}, {2, 0}}, true)) == std::vector<int>{0, 1, 2});
    CHECK(find_directed_cycle(from_edges(2, {{1, 1}}, true)) == std::vector<int>{1});
    CHECK_FALSE(find_directed_cycle(from_edges(3, {{0, 1}, {0, 2}, {1, 2}}, true)).has_value());
    std::mt19937_64 rng(507);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 15);
        const auto g = from_edges(n, testing::random_edges(n, static_cast<int>(rng() % 20), rng), true);
        const auto d = testing::floyd_warshall(g);
        bool expected = false;
        for (int u = 0; u < n; ++u)
            for (int v : g[static_cast<std::size_t>(u)])
                if (d[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)] != -1) expected = true;
        const auto cycle = find_directed_cycle(g);
        REQUIRE(cycle.has_value() == expected);
        if (!cycle) continue;
        const auto& c = *cycle;
        REQUIRE(std::set<int>(c.begin(), c.end()).size() == c.size());
        for (std::size_t i = 0; i < c.size(); ++i) REQUIRE(testing::has_edge(g, c[i], c[(i + 1) % c.size()]));
    }
}

TEST_CASE("undirected cycles, including self-loops and parallel edges") {
    CHECK(find_undirected_cycle(3, {{0, 1}, {1, 2}}) == std::nullopt);
    CHECK(find_undirected_cycle(2, {{0, 1}, {1, 0}}).value().size() == 2);
    CHECK(find_undirected_cycle(2, {{1, 1}}) == std::vector<int>{1});
    std::mt19937_64 rng(508);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 15);
        const auto edges = testing::random_edges(n, static_cast<int>(rng() % 16), rng);
        const auto components = connected_components(from_edges(n, edges, false));
        const bool expected = static_cast<int>(edges.size()) > n - components.count;
        const auto cycle = find_undirected_cycle(n, edges);
        REQUIRE(cycle.has_value() == expected);
        if (!cycle) continue;
        const auto& c = *cycle;
        REQUIRE(std::set<int>(c.begin(), c.end()).size() == c.size());
        std::multiset<std::pair<int, int>> available;
        for (const auto& [u, v] : edges) available.insert({std::min(u, v), std::max(u, v)});
        for (std::size_t i = 0; i < c.size(); ++i) {
            const int u = c[i];
            const int v = c[(i + 1) % c.size()];
            const auto it = available.find({std::min(u, v), std::max(u, v)});
            REQUIRE(it != available.end());
            available.erase(it);
        }
    }
}
