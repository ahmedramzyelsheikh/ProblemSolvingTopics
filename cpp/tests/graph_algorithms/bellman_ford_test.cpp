#include <doctest/doctest.h>

#include <random>
#include <set>
#include <vector>

#include "graph_algorithms/bellman_ford.hpp"
#include "weighted_test_support.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("Bellman-Ford distances and minus infinity") {
    const std::vector<WeightedEdge> edges{{0, 1, 4}, {0, 2, 5}, {1, 2, -3}, {2, 3, 2}, {3, 4, -1}, {4, 3, -2}, {5, 0, 1}};
    const auto r = bellman_ford(6, edges, 0);
    CHECK(r.negative_cycle);
    CHECK(r.distance == std::vector<long long>{0, 4, 1, kNegativeInfinity, kNegativeInfinity, kUnreachable});
    CHECK_FALSE(bellman_ford(3, {{0, 1, -5}, {1, 2, 3}}, 0).negative_cycle);
    CHECK(find_negative_cycle(3, {{0, 1, 1}, {1, 2, 1}}) == std::nullopt);
    CHECK(find_negative_cycle(1, {{0, 0, -1}}) == std::vector<int>{0});
    std::mt19937_64 rng(602);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 9);
        const auto edges_r = testing::random_weighted_edges(n, static_cast<int>(rng() % 18), -4, 10, rng);
        const auto negative = testing::on_negative_cycle(n, edges_r);
        const auto reach = testing::reachability(n, edges_r);
        const int s = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto result = bellman_ford(n, edges_r, s);
        const auto relaxed = testing::relax_all_pairs(n, edges_r);
        bool any = false;
        for (int v = 0; v < n; ++v) {
            bool minus_infinity = false;
            for (int k = 0; k < n; ++k)
                if (negative[static_cast<std::size_t>(k)] && reach[static_cast<std::size_t>(s)][static_cast<std::size_t>(k)] &&
                    reach[static_cast<std::size_t>(k)][static_cast<std::size_t>(v)])
                    minus_infinity = true;
            any = any || minus_infinity;
            const long long got = result.distance[static_cast<std::size_t>(v)];
            if (minus_infinity) {
                REQUIRE(got == kNegativeInfinity);
            } else if (!reach[static_cast<std::size_t>(s)][static_cast<std::size_t>(v)]) {
                REQUIRE(got == kUnreachable);
            } else {
                REQUIRE(got == relaxed[static_cast<std::size_t>(s)][static_cast<std::size_t>(v)]);
            }
        }
        REQUIRE(result.negative_cycle == any);
        bool exists = false;
        for (bool x : negative) exists = exists || x;
        const auto cycle = find_negative_cycle(n, edges_r);
        REQUIRE(cycle.has_value() == exists);
        if (!cycle) continue;
        const auto& c = *cycle;
        REQUIRE(std::set<int>(c.begin(), c.end()).size() == c.size());
        long long total = 0;
        for (std::size_t i = 0; i < c.size(); ++i) {
            long long best = kUnreachable;
            for (const auto& e : edges_r)
                if (e.from == c[i] && e.to == c[(i + 1) % c.size()]) best = std::min(best, e.weight);
            REQUIRE(best != kUnreachable);
            total += best;
        }
        REQUIRE(total < 0);
    }
}
