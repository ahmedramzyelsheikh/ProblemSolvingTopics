#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "graphs/zero_one_bfs.hpp"

using namespace ps::graphs;

TEST_CASE("0-1 BFS matches Bellman-Ford") {
    WeightedGraph graph(4);
    graph[0].push_back({1, 1});
    graph[0].push_back({2, 0});
    graph[2].push_back({1, 0});
    graph[1].push_back({3, 1});
    CHECK(zero_one_bfs(graph, 0) == std::vector<int>{0, 0, 0, 1});
    graph[3].push_back({0, 2});
    CHECK_THROWS_AS(zero_one_bfs(graph, 0), std::invalid_argument);
    std::mt19937_64 rng(505);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 25);
        WeightedGraph g(static_cast<std::size_t>(n));
        const int m = static_cast<int>(rng() % 60);
        for (int i = 0; i < m; ++i) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            g[static_cast<std::size_t>(u)].push_back({v, static_cast<int>(rng() % 2)});
        }
        const int source = static_cast<int>(rng() % static_cast<unsigned>(n));
        std::vector<int> d(static_cast<std::size_t>(n), -1);
        d[static_cast<std::size_t>(source)] = 0;
        for (int round = 0; round < n; ++round)
            for (int u = 0; u < n; ++u) {
                if (d[static_cast<std::size_t>(u)] == -1) continue;
                for (const auto& [v, w] : g[static_cast<std::size_t>(u)]) {
                    auto& dv = d[static_cast<std::size_t>(v)];
                    if (dv == -1 || d[static_cast<std::size_t>(u)] + w < dv) dv = d[static_cast<std::size_t>(u)] + w;
                }
            }
        REQUIRE(zero_one_bfs(g, source) == d);
    }
}
