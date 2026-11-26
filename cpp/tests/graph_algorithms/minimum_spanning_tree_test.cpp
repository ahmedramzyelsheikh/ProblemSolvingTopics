#include <doctest/doctest.h>

#include <optional>
#include <random>
#include <set>
#include <vector>

#include "graph_algorithms/minimum_spanning_tree.hpp"
#include "trees/dsu.hpp"
#include "weighted_test_support.hpp"

using namespace ps::graph_algorithms;

namespace {

void check_forest(int n, const std::vector<WeightedEdge>& edges, const SpanningForest& forest, int components) {
    ps::trees::DisjointSetUnion dsu(n);
    long long total = 0;
    for (int id : forest.edges) {
        const auto& e = edges[static_cast<std::size_t>(id)];
        REQUIRE(dsu.unite(e.from, e.to));
        total += e.weight;
    }
    REQUIRE(total == forest.weight);
    REQUIRE(dsu.components() == components);
    REQUIRE(forest.components == components);
}

}

TEST_CASE("Kruskal, Prim and Boruvka agree with brute force") {
    const std::vector<WeightedEdge> edges{{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {3, 4, 3}};
    CHECK(kruskal(5, edges).weight == 11);
    CHECK(prim(5, edges).weight == 11);
    CHECK(boruvka(5, edges).weight == 11);
    const long long inf = kUnreachable;
    CHECK(prim_dense({{inf, 4, 1}, {4, inf, 2}, {1, 2, inf}}) == 3);
    CHECK_FALSE(prim_dense({{inf, inf}, {inf, inf}}).has_value());
    std::mt19937_64 rng(605);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 7);
        const int m = static_cast<int>(rng() % 11);
        const auto random = testing::random_weighted_edges(n, m, -5, 10, rng);
        ps::trees::DisjointSetUnion all(n);
        for (const auto& e : random) all.unite(e.from, e.to);
        const int components = all.components();
        std::optional<long long> best;
        for (int mask = 0; mask < (1 << m); ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != n - components) continue;
            ps::trees::DisjointSetUnion dsu(n);
            long long total = 0;
            bool forest = true;
            for (int i = 0; i < m && forest; ++i) {
                if (!(mask >> i & 1)) continue;
                forest = dsu.unite(random[static_cast<std::size_t>(i)].from, random[static_cast<std::size_t>(i)].to);
                total += random[static_cast<std::size_t>(i)].weight;
            }
            if (forest && (!best || total < *best)) best = total;
        }
        const auto k = kruskal(n, random);
        const auto p = prim(n, random);
        const auto b = boruvka(n, random);
        REQUIRE(best.has_value());
        REQUIRE(k.weight == *best);
        REQUIRE(p.weight == *best);
        REQUIRE(b.weight == *best);
        check_forest(n, random, k, components);
        check_forest(n, random, p, components);
        check_forest(n, random, b, components);
        std::vector<std::vector<long long>> matrix(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n), kUnreachable));
        for (const auto& e : random) {
            if (e.from == e.to) continue;
            auto& x = matrix[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)];
            x = std::min(x, e.weight);
            matrix[static_cast<std::size_t>(e.to)][static_cast<std::size_t>(e.from)] = x;
        }
        const auto dense = prim_dense(matrix);
        REQUIRE(dense.has_value() == (components == 1));
        if (dense) REQUIRE(*dense == *best);
    }
}
