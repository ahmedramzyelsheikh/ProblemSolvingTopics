#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

#include "flows/min_cut.hpp"

using namespace ps::flows;

TEST_CASE("minimum cut: value, sides and edges") {
    std::mt19937_64 rng(11201);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 7);
        std::vector<std::tuple<int, int, long long>> edges;
        const int m = static_cast<int>(rng() % 16);
        FlowNetwork g(n);
        for (int i = 0; i < m; ++i) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            const long long c = static_cast<long long>(rng() % 7);
            edges.emplace_back(u, v, c);
            g.add_edge(u, v, c);
        }
        long long best = LLONG_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (!(mask & 1) || (mask >> (n - 1) & 1)) continue;
            long long cut = 0;
            for (const auto& [u, v, c] : edges) {
                if ((mask >> u & 1) && !(mask >> v & 1)) cut += c;
            }
            best = std::min(best, cut);
        }
        const MinCut cut = min_cut(g, 0, n - 1);
        REQUIRE(cut.value == best);
        REQUIRE(cut.source_side[0]);
        REQUIRE_FALSE(cut.source_side[n - 1]);
        long long total = 0;
        for (int id : cut.edges) {
            total += g.capacity(id);
            REQUIRE(g.flow(id) == g.capacity(id));
        }
        REQUIRE(total == cut.value);
    }
}

TEST_CASE("maximum-weight closure equals the best closed subset") {
    const auto [value, chosen] = max_weight_closure({5, -3, 4, -6}, {{0, 1}, {2, 3}});
    CHECK(value == 2);
    CHECK(chosen == std::vector<char>{1, 1, 0, 0});
    std::mt19937_64 rng(11202);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 9);
        std::vector<long long> weight(static_cast<std::size_t>(n));
        for (auto& w : weight) w = static_cast<long long>(rng() % 21) - 10;
        std::vector<std::pair<int, int>> dependencies;
        const int m = static_cast<int>(rng() % 12);
        for (int i = 0; i < m; ++i) dependencies.emplace_back(static_cast<int>(rng() % static_cast<unsigned>(n)), static_cast<int>(rng() % static_cast<unsigned>(n)));
        long long best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool closed = true;
            for (const auto& [a, b] : dependencies) closed = closed && (!(mask >> a & 1) || (mask >> b & 1));
            if (!closed) continue;
            long long total = 0;
            for (int v = 0; v < n; ++v) {
                if (mask >> v & 1) total += weight[v];
            }
            best = std::max(best, total);
        }
        const auto [got, set] = max_weight_closure(weight, dependencies);
        REQUIRE(got == best);
        long long total = 0;
        for (int v = 0; v < n; ++v) {
            if (set[v]) total += weight[v];
        }
        REQUIRE(total == got);
        for (const auto& [a, b] : dependencies) REQUIRE((!set[a] || set[b]));
    }
}
