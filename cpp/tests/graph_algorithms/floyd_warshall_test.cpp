#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "graph_algorithms/bellman_ford.hpp"
#include "graph_algorithms/floyd_warshall.hpp"
#include "weighted_test_support.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("Floyd-Warshall matches Bellman-Ford from every source") {
    const auto pairs = floyd_warshall(4, {{0, 1, 3}, {1, 2, -2}, {0, 2, 4}, {2, 3, 1}});
    CHECK(pairs.distance[0][3] == 2);
    CHECK(all_pairs_path(pairs, 0, 3) == std::vector<int>{0, 1, 2, 3});
    CHECK(pairs.distance[3][0] == kUnreachable);
    CHECK(all_pairs_path(pairs, 3, 0).empty());
    const auto negative = floyd_warshall(3, {{0, 1, 1}, {1, 1, -1}, {1, 2, 1}});
    CHECK(negative.distance[0][2] == kNegativeInfinity);
    CHECK(negative.distance[2][0] == kUnreachable);
    std::mt19937_64 rng(603);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 9);
        const auto edges = testing::random_weighted_edges(n, static_cast<int>(rng() % 20), -3, 10, rng);
        const auto all = floyd_warshall(n, edges);
        for (int s = 0; s < n; ++s) {
            const auto single = bellman_ford(n, edges, s);
            REQUIRE(all.distance[static_cast<std::size_t>(s)] == single.distance);
            for (int t = 0; t < n; ++t) {
                const auto path = all_pairs_path(all, s, t);
                const long long d = all.distance[static_cast<std::size_t>(s)][static_cast<std::size_t>(t)];
                if (d == kUnreachable || d == kNegativeInfinity) {
                    REQUIRE(path.empty());
                    continue;
                }
                long long total = 0;
                for (std::size_t i = 1; i < path.size(); ++i) {
                    long long best = kUnreachable;
                    for (const auto& e : edges)
                        if (e.from == path[i - 1] && e.to == path[i]) best = std::min(best, e.weight);
                    REQUIRE(best != kUnreachable);
                    total += best;
                }
                REQUIRE(total == d);
            }
        }
        std::vector<std::vector<bool>> adjacency(static_cast<std::size_t>(n), std::vector<bool>(static_cast<std::size_t>(n), false));
        for (const auto& e : edges) adjacency[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)] = true;
        REQUIRE(transitive_closure(adjacency) == testing::reachability(n, edges));
    }
}
