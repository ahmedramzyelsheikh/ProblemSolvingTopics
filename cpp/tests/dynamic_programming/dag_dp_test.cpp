#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <functional>
#include <random>
#include <stdexcept>
#include <vector>

#include "dynamic_programming/dag_dp.hpp"

using namespace ps::dp;

TEST_CASE("DP on a DAG: longest and shortest paths, path counts") {
    const std::vector<WeightedArc> arcs{{0, 1, 1}, {1, 3, 1}, {0, 2, 1}, {2, 3, 1}, {3, 4, 1}, {0, 4, 1}};
    const auto longest = longest_paths(5, arcs, 0);
    CHECK(longest.distance[4] == 3);
    CHECK(path_to(longest, 0, 4).size() == 4);
    CHECK(shortest_paths(5, arcs, 0).distance[4] == 1);
    CHECK(count_paths(5, arcs, 0, 1'000'000'007)[4] == 3);
    CHECK_THROWS_AS(dag_order(2, {{0, 1, 1}, {1, 0, 1}}), std::invalid_argument);
    std::mt19937_64 rng(907);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 8);
        std::vector<int> label(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) label[i] = i;
        std::shuffle(label.begin(), label.end(), rng);
        std::vector<WeightedArc> edges;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (rng() % 3 == 0) edges.push_back({label[i], label[j], static_cast<long long>(rng() % 21) - 10});
            }
        }
        const int source = static_cast<int>(rng() % static_cast<unsigned>(n));
        std::vector<long long> best_long(static_cast<std::size_t>(n), LLONG_MIN);
        std::vector<long long> best_short(static_cast<std::size_t>(n), LLONG_MAX);
        std::vector<long long> ways(static_cast<std::size_t>(n), 0);
        std::function<void(int, long long)> walk = [&](int v, long long length) {
            best_long[v] = std::max(best_long[v], length);
            best_short[v] = std::min(best_short[v], length);
            ++ways[v];
            for (const auto& e : edges) {
                if (e.from == v) walk(e.to, length + e.weight);
            }
        };
        walk(source, 0);
        const auto lp = longest_paths(n, edges, source);
        const auto sp = shortest_paths(n, edges, source);
        const auto cp = count_paths(n, edges, source, 1'000'000'007);
        for (int v = 0; v < n; ++v) {
            REQUIRE(lp.distance[v] == best_long[v]);
            REQUIRE(sp.distance[v] == best_short[v]);
            REQUIRE(cp[v] == ways[v]);
            const auto route = path_to(lp, source, v);
            if (best_long[v] == LLONG_MIN) {
                REQUIRE(route.empty());
                continue;
            }
            REQUIRE(route.front() == source);
            REQUIRE(route.back() == v);
            long long length = 0;
            for (std::size_t i = 0; i + 1 < route.size(); ++i) {
                long long w = LLONG_MIN;
                for (const auto& e : edges) {
                    if (e.from == route[i] && e.to == route[i + 1]) w = std::max(w, e.weight);
                }
                REQUIRE(w != LLONG_MIN);
                length += w;
            }
            REQUIRE(length == best_long[v]);
        }
    }
}
