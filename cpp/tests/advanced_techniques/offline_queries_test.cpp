#include <doctest/doctest.h>

#include <queue>
#include <random>
#include <set>
#include <tuple>
#include <vector>

#include "advanced_techniques/offline_queries.hpp"

using namespace ps::advanced_techniques;

TEST_CASE("distinct values in ranges, offline") {
    CHECK(distinct_in_ranges({1, 2, 1, 3, 2}, {{0, 4}, {1, 2}, {2, 2}, {0, 2}}) == std::vector<int>{3, 2, 1, 2});
    std::mt19937_64 rng(14001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        std::vector<int> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<int>(rng() % 8);
        std::vector<std::pair<int, int>> queries(rng() % 30);
        for (auto& [l, r] : queries) {
            l = static_cast<int>(rng() % static_cast<unsigned>(n));
            r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l));
        }
        const std::vector<int> answer = distinct_in_ranges(a, queries);
        for (std::size_t q = 0; q < queries.size(); ++q) {
            const std::set<int> values(a.begin() + queries[q].first, a.begin() + queries[q].second + 1);
            REQUIRE(answer[q] == static_cast<int>(values.size()));
        }
    }
}

TEST_CASE("connectivity under a weight limit, offline") {
    std::mt19937_64 rng(14002);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 10);
        std::vector<std::tuple<int, int, long long>> edges(rng() % 20);
        for (auto& [u, v, w] : edges) {
            u = static_cast<int>(rng() % static_cast<unsigned>(n));
            v = static_cast<int>(rng() % static_cast<unsigned>(n));
            w = static_cast<long long>(rng() % 10);
        }
        std::vector<std::tuple<int, int, long long>> queries(rng() % 20);
        for (auto& [u, v, limit] : queries) {
            u = static_cast<int>(rng() % static_cast<unsigned>(n));
            v = static_cast<int>(rng() % static_cast<unsigned>(n));
            limit = static_cast<long long>(rng() % 12) - 1;
        }
        const std::vector<bool> answer = threshold_connectivity(n, edges, queries);
        for (std::size_t q = 0; q < queries.size(); ++q) {
            const auto [s, t, limit] = queries[q];
            std::vector<char> seen(static_cast<std::size_t>(n), 0);
            std::queue<int> bfs;
            bfs.push(s);
            seen[s] = 1;
            while (!bfs.empty()) {
                const int x = bfs.front();
                bfs.pop();
                for (const auto& [u, v, w] : edges) {
                    if (w > limit) continue;
                    const int y = u == x ? v : (v == x ? u : -1);
                    if (y >= 0 && !seen[y]) {
                        seen[y] = 1;
                        bfs.push(y);
                    }
                }
            }
            REQUIRE(answer[q] == static_cast<bool>(seen[t]));
        }
    }
}
