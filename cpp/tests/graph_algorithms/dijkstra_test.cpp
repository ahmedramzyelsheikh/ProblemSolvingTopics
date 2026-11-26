#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "graph_algorithms/dijkstra.hpp"
#include "weighted_test_support.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("Dijkstra matches repeated relaxation") {
    const std::vector<WeightedEdge> edges{{0, 1, 4}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}, {2, 3, 5}};
    const auto graph = weighted_graph(5, edges, true);
    const auto paths = dijkstra(graph, 0);
    CHECK(paths.distance == std::vector<long long>{0, 3, 1, 4, kUnreachable});
    CHECK(path_to(paths, 3) == std::vector<int>{0, 2, 1, 3});
    CHECK(path_to(paths, 4).empty());
    CHECK_THROWS_AS(dijkstra(weighted_graph(2, {{0, 1, -1}}, true), 0), std::invalid_argument);
    std::mt19937_64 rng(601);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 20);
        const auto random = testing::random_weighted_edges(n, static_cast<int>(rng() % 60), 0, 20, rng);
        const bool directed = rng() % 2 == 0;
        auto all_edges = random;
        if (!directed)
            for (const auto& e : random) all_edges.push_back({e.to, e.from, e.weight});
        const auto expected = testing::relax_all_pairs(n, all_edges);
        const auto g = weighted_graph(n, random, directed);
        std::vector<std::vector<long long>> matrix(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n), kUnreachable));
        for (const auto& e : all_edges) {
            auto& x = matrix[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)];
            x = std::min(x, e.weight);
        }
        const int s = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto r = dijkstra(g, s);
        REQUIRE(r.distance == expected[static_cast<std::size_t>(s)]);
        REQUIRE(dijkstra_dense(matrix, s) == expected[static_cast<std::size_t>(s)]);
        for (int v = 0; v < n; ++v) {
            const auto path = path_to(r, v);
            if (r.distance[static_cast<std::size_t>(v)] == kUnreachable) {
                REQUIRE(path.empty());
                continue;
            }
            long long total = 0;
            for (std::size_t i = 1; i < path.size(); ++i) total += matrix[static_cast<std::size_t>(path[i - 1])][static_cast<std::size_t>(path[i])];
            REQUIRE(path.front() == s);
            REQUIRE(total == r.distance[static_cast<std::size_t>(v)]);
        }
    }
}
