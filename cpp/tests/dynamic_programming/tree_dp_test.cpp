#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

#include "dynamic_programming/tree_dp.hpp"

using namespace ps::dp;

TEST_CASE("tree DP: independent sets, matchings and vertex covers") {
    const auto path = ps::trees::adjacency_from_edges(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}});
    CHECK(max_weight_independent_set(path, {1, 1, 1, 1, 1}) == 3);
    CHECK(max_matching(path) == 2);
    CHECK(min_vertex_cover(path) == 2);
    CHECK(count_independent_sets(path, 1'000'000'007) == 13);
    std::mt19937_64 rng(1004);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 12);
        std::vector<std::pair<int, int>> edges;
        std::vector<int> label(static_cast<std::size_t>(n));
        std::iota(label.begin(), label.end(), 0);
        std::shuffle(label.begin(), label.end(), rng);
        for (int v = 1; v < n; ++v) edges.push_back({label[v], label[static_cast<int>(rng() % static_cast<unsigned>(v))]});
        const auto adjacency = ps::trees::adjacency_from_edges(n, edges);
        std::vector<long long> weight(static_cast<std::size_t>(n));
        for (auto& w : weight) w = static_cast<long long>(rng() % 20);
        long long best_set = 0;
        long long sets = 0;
        int cover = n;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool independent = true;
            bool covers = true;
            for (const auto& [u, v] : edges) {
                if ((mask >> u & 1) && (mask >> v & 1)) independent = false;
                if (!(mask >> u & 1) && !(mask >> v & 1)) covers = false;
            }
            if (independent) {
                ++sets;
                long long total = 0;
                for (int v = 0; v < n; ++v) {
                    if (mask >> v & 1) total += weight[v];
                }
                best_set = std::max(best_set, total);
            }
            if (covers) cover = std::min(cover, __builtin_popcount(static_cast<unsigned>(mask)));
        }
        int matching = 0;
        const int m = static_cast<int>(edges.size());
        for (int mask = 0; mask < (1 << m); ++mask) {
            std::vector<int> used(static_cast<std::size_t>(n), 0);
            bool ok = true;
            for (int e = 0; e < m && ok; ++e) {
                if (!(mask >> e & 1)) continue;
                if (used[edges[e].first]++ || used[edges[e].second]++) ok = false;
            }
            if (ok) matching = std::max(matching, __builtin_popcount(static_cast<unsigned>(mask)));
        }
        REQUIRE(max_weight_independent_set(adjacency, weight) == best_set);
        REQUIRE(count_independent_sets(adjacency, 1'000'000'007) == sets);
        REQUIRE(min_vertex_cover(adjacency) == cover);
        REQUIRE(max_matching(adjacency) == matching);
    }
}
