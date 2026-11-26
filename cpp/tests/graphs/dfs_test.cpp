#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "graph_test_support.hpp"
#include "graphs/dfs.hpp"

using namespace ps::graphs;

TEST_CASE("DFS times nest like brackets and components match reachability") {
    const auto graph = from_edges(5, {{0, 1}, {1, 2}, {0, 3}}, true);
    const auto result = depth_first_search(graph);
    CHECK(result.preorder == std::vector<int>{0, 1, 2, 3, 4});
    CHECK(result.postorder == std::vector<int>{2, 1, 3, 0, 4});
    CHECK(result.tin == std::vector<int>{0, 1, 2, 5, 8});
    CHECK(result.tout == std::vector<int>{7, 4, 3, 6, 9});
    const auto components = connected_components(from_edges(5, {{0, 1}, {3, 4}}, false));
    CHECK(components.count == 3);
    CHECK(components.id == std::vector<int>{0, 0, 1, 2, 2});
    std::mt19937_64 rng(503);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 25);
        const auto edges = testing::random_edges(n, static_cast<int>(rng() % 40), rng);
        const auto g = from_edges(n, edges, true);
        const auto r = depth_first_search(g);
        const auto d = testing::floyd_warshall(g);
        REQUIRE(r.preorder.size() == static_cast<std::size_t>(n));
        REQUIRE(r.postorder.size() == static_cast<std::size_t>(n));
        for (int v = 0; v < n; ++v) {
            const auto sv = static_cast<std::size_t>(v);
            REQUIRE(r.tin[sv] < r.tout[sv]);
            const int p = r.parent[sv];
            if (p != -1) {
                REQUIRE(testing::has_edge(g, p, v));
                REQUIRE(r.tin[static_cast<std::size_t>(p)] < r.tin[sv]);
                REQUIRE(r.tout[sv] < r.tout[static_cast<std::size_t>(p)]);
            }
            for (int u = 0; u < n; ++u) {
                const auto su = static_cast<std::size_t>(u);
                const bool nested = r.tin[su] < r.tin[sv] && r.tout[sv] < r.tout[su];
                const bool disjoint = r.tout[su] < r.tin[sv] || r.tout[sv] < r.tin[su];
                REQUIRE((u == v || nested || disjoint || (r.tin[sv] < r.tin[su] && r.tout[su] < r.tout[sv])));
            }
        }
        for (const auto& [u, v] : edges) {
            const auto su = static_cast<std::size_t>(u);
            const auto sv = static_cast<std::size_t>(v);
            const bool starts_after_u_finished = r.tin[sv] > r.tout[su];
            REQUIRE_FALSE(starts_after_u_finished);
        }
        const auto und = from_edges(n, edges, false);
        const auto c = connected_components(und);
        const auto du = testing::floyd_warshall(und);
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                REQUIRE((c.id[static_cast<std::size_t>(u)] == c.id[static_cast<std::size_t>(v)]) == (du[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] != -1));
        int maximum = -1;
        for (int id : c.id) maximum = std::max(maximum, id);
        REQUIRE(c.count == maximum + 1);
    }
}
