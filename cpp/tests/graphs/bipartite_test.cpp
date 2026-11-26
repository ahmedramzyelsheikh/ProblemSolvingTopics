#include <doctest/doctest.h>

#include <random>
#include <set>
#include <vector>

#include "graph_test_support.hpp"
#include "graphs/bipartite.hpp"

using namespace ps::graphs;

TEST_CASE("bipartite check with colouring or an odd cycle") {
    const auto square = check_bipartite(from_edges(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}}, false));
    CHECK(square.bipartite);
    CHECK(square.colour == std::vector<int>{0, 1, 0, 1});
    const auto pentagon = check_bipartite(from_edges(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}}, false));
    CHECK_FALSE(pentagon.bipartite);
    CHECK(pentagon.odd_cycle.size() == 5);
    CHECK(check_bipartite(from_edges(1, {{0, 0}}, false)).odd_cycle == std::vector<int>{0});
    std::mt19937_64 rng(509);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 10);
        const auto edges = testing::random_edges(n, static_cast<int>(rng() % 14), rng);
        const auto g = from_edges(n, edges, false);
        bool expected = false;
        for (int mask = 0; mask < (1 << n) && !expected; ++mask) {
            bool ok = true;
            for (const auto& [u, v] : edges) ok = ok && ((mask >> u & 1) != (mask >> v & 1));
            expected = ok;
        }
        const auto r = check_bipartite(g);
        REQUIRE(r.bipartite == expected);
        if (r.bipartite) {
            for (const auto& [u, v] : edges) REQUIRE(r.colour[static_cast<std::size_t>(u)] != r.colour[static_cast<std::size_t>(v)]);
        } else {
            const auto& c = r.odd_cycle;
            REQUIRE(c.size() % 2 == 1);
            REQUIRE(std::set<int>(c.begin(), c.end()).size() == c.size());
            for (std::size_t i = 0; i < c.size(); ++i) REQUIRE(testing::has_edge(g, c[i], c[(i + 1) % c.size()]));
        }
    }
}
