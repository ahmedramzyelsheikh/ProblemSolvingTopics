#include <doctest/doctest.h>

#include <random>
#include <set>
#include <utility>
#include <vector>

#include "advanced_techniques/bitset_optimisation.hpp"

using namespace ps::advanced_techniques;

TEST_CASE("shifting a dynamic bitset across word boundaries") {
    std::mt19937_64 rng(14301);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int bits = 1 + static_cast<int>(rng() % 300);
        DynamicBitset b(bits);
        std::vector<bool> naive(static_cast<std::size_t>(bits), false);
        for (int k = 0; k < 20; ++k) {
            const int i = static_cast<int>(rng() % static_cast<unsigned>(bits));
            b.set(i);
            naive[i] = true;
        }
        const int shift = static_cast<int>(rng() % 200);
        b.or_shift_left(shift);
        std::vector<bool> expected = naive;
        for (int i = 0; i + shift < bits; ++i) {
            if (naive[i]) expected[i + shift] = true;
        }
        int count = 0;
        for (int i = 0; i < bits; ++i) {
            REQUIRE(b.test(i) == expected[i]);
            count += expected[i];
        }
        REQUIRE(b.count() == count);
    }
}

TEST_CASE("subset sums with a bitset") {
    const DynamicBitset sums = subset_sums({3, 5, 9}, 20);
    const std::set<int> expected{0, 3, 5, 8, 9, 12, 14, 17};
    for (int s = 0; s <= 20; ++s) CHECK(sums.test(s) == (expected.count(s) == 1));
    std::mt19937_64 rng(14302);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<int> weights(rng() % 10);
        for (auto& w : weights) w = 1 + static_cast<int>(rng() % 40);
        const int limit = static_cast<int>(rng() % 300);
        std::vector<bool> dp(static_cast<std::size_t>(limit + 1), false);
        dp[0] = true;
        for (int w : weights) {
            for (int s = limit; s >= w; --s) dp[s] = dp[s] || dp[s - w];
        }
        const DynamicBitset fast = subset_sums(weights, limit);
        for (int s = 0; s <= limit; ++s) REQUIRE(fast.test(s) == dp[s]);
    }
}

TEST_CASE("DAG reachability counts and triangles") {
    std::mt19937_64 rng(14303);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 80);
        std::vector<std::pair<int, int>> edges;
        std::set<std::pair<int, int>> unique;
        const int m = static_cast<int>(rng() % 200);
        for (int i = 0; i < m; ++i) {
            int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            if (u == v) continue;
            if (u > v) std::swap(u, v);
            edges.emplace_back(u, v);  // u < v: acyclic
            unique.insert({u, v});
        }
        const std::vector<int> counts = reachable_counts(n, edges);
        for (int s = 0; s < n; ++s) {
            std::vector<char> seen(static_cast<std::size_t>(n), 0);
            seen[s] = 1;
            int reached = 1;
            for (int v = s; v < n; ++v) {
                if (!seen[v]) continue;
                for (const auto& [a, b] : edges) {
                    if (a == v && !seen[b]) {
                        seen[b] = 1;
                        ++reached;
                    }
                }
            }
            REQUIRE(counts[s] == reached);
        }
        const std::vector<std::pair<int, int>> simple(unique.begin(), unique.end());
        long long triangles = 0;
        for (int a = 0; a < n; ++a) {
            for (int b = a + 1; b < n; ++b) {
                if (!unique.count({a, b})) continue;
                for (int c = b + 1; c < n; ++c) triangles += unique.count({a, c}) && unique.count({b, c});
            }
        }
        REQUIRE(count_triangles(n, simple) == triangles);
    }
}
