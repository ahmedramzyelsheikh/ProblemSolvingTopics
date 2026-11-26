#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "connectivity_test_support.hpp"
#include "graph_algorithms/strongly_connected_components.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("Tarjan and Kosaraju find the same SCCs in topological order") {
    const auto graph = ps::graphs::from_edges(6, {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 3}, {5, 4}}, true);
    for (const auto& scc : {tarjan_scc(graph), kosaraju_scc(graph)}) {
        CHECK(scc.count == 3);
        CHECK(scc.component[0] == scc.component[2]);
        CHECK(scc.component[3] == scc.component[4]);
        CHECK(scc.component[0] < scc.component[3]);
        CHECK(scc.component[5] < scc.component[4]);
    }
    std::mt19937_64 rng(611);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 15);
        const auto edges = testing::random_edge_list(n, static_cast<int>(rng() % 30), rng);
        const auto g = ps::graphs::from_edges(n, edges, true);
        const auto r = testing::reach(n, edges, true);
        for (const auto& scc : {tarjan_scc(g), kosaraju_scc(g)}) {
            for (int u = 0; u < n; ++u)
                for (int v = 0; v < n; ++v) {
                    const bool same = r[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] && r[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)];
                    REQUIRE((scc.component[static_cast<std::size_t>(u)] == scc.component[static_cast<std::size_t>(v)]) == same);
                }
            for (int c = 0; c < scc.count; ++c)
                for (int d : scc.dag[static_cast<std::size_t>(c)]) REQUIRE(c < d);
            for (const auto& [u, v] : edges) REQUIRE(scc.component[static_cast<std::size_t>(u)] <= scc.component[static_cast<std::size_t>(v)]);
        }
    }
}
