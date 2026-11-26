#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "graph_test_support.hpp"
#include "graphs/graph.hpp"

using namespace ps::graphs;

TEST_CASE("adjacency lists, matrix and compressed rows agree") {
    const EdgeList edges{{0, 1}, {1, 2}, {2, 0}, {2, 2}};
    const auto directed = from_edges(3, edges, true);
    CHECK(directed[2] == std::vector<int>{0, 2});
    CHECK(in_degrees(directed) == std::vector<int>{1, 1, 2});
    const auto undirected = from_edges(3, edges, false);
    CHECK(undirected[2] == std::vector<int>{1, 0, 2, 2});
    const auto matrix = adjacency_matrix(3, edges, false);
    CHECK(matrix[0][2] == 1);
    CHECK(matrix[2][2] == 1);
    CHECK_THROWS_AS(from_edges(2, {{0, 2}}, true), std::out_of_range);
    std::mt19937_64 rng(501);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 20);
        const auto random = testing::random_edges(n, static_cast<int>(rng() % 60), rng);
        for (bool is_directed : {true, false}) {
            const auto lists = from_edges(n, random, is_directed);
            const auto m = adjacency_matrix(n, random, is_directed);
            const CompressedGraph compressed(n, random, is_directed);
            REQUIRE(compressed.vertex_count() == n);
            for (int u = 0; u < n; ++u) {
                const auto span = compressed.neighbours(u);
                REQUIRE(std::vector<int>(span.begin(), span.end()) == lists[static_cast<std::size_t>(u)]);
                for (int v = 0; v < n; ++v) {
                    const auto count = std::count(lists[static_cast<std::size_t>(u)].begin(), lists[static_cast<std::size_t>(u)].end(), v);
                    const auto expected = (!is_directed && u == v) ? count / 2 : count;
                    REQUIRE(m[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] == expected);
                }
            }
        }
    }
}
