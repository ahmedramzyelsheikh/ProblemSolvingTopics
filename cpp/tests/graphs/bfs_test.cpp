#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "graph_test_support.hpp"
#include "graphs/bfs.hpp"

using namespace ps::graphs;

TEST_CASE("BFS distances, paths and multi-source origins") {
    const auto graph = from_edges(6, {{0, 1}, {1, 2}, {0, 3}, {3, 2}, {2, 4}}, false);
    const auto result = bfs(graph, 0);
    CHECK(result.distance == std::vector<int>{0, 1, 2, 1, 3, -1});
    CHECK(reconstruct_path(result, 4).size() == 4);
    CHECK(reconstruct_path(result, 5).empty());
    const auto multi = multi_source_bfs(graph, {0, 4});
    CHECK(multi.distance == std::vector<int>{0, 1, 1, 1, 0, -1});
    CHECK(multi.origin[2] == 4);
    std::mt19937_64 rng(502);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 25);
        const bool directed = rng() % 2 == 0;
        const auto g = from_edges(n, testing::random_edges(n, static_cast<int>(rng() % 50), rng), directed);
        const auto d = testing::floyd_warshall(g);
        std::vector<int> sources;
        const int k = 1 + static_cast<int>(rng() % 3);
        for (int i = 0; i < k; ++i) sources.push_back(static_cast<int>(rng() % static_cast<unsigned>(n)));
        const auto r = multi_source_bfs(g, sources);
        for (int v = 0; v < n; ++v) {
            int best = -1;
            for (int s : sources) {
                const int x = d[static_cast<std::size_t>(s)][static_cast<std::size_t>(v)];
                if (x != -1 && (best == -1 || x < best)) best = x;
            }
            REQUIRE(r.distance[static_cast<std::size_t>(v)] == best);
            if (best == -1) continue;
            const int origin = r.origin[static_cast<std::size_t>(v)];
            REQUIRE(d[static_cast<std::size_t>(origin)][static_cast<std::size_t>(v)] == best);
            const auto path = reconstruct_path(r, v);
            REQUIRE(path.size() == static_cast<std::size_t>(best) + 1);
            REQUIRE(path.front() == origin);
            for (std::size_t i = 1; i < path.size(); ++i) REQUIRE(testing::has_edge(g, path[i - 1], path[i]));
        }
    }
}
