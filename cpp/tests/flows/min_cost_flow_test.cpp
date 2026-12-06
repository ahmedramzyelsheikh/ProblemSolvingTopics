#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

#include "flows/dinic.hpp"
#include "flows/min_cost_flow.hpp"

using namespace ps::flows;

namespace {

struct Arc {
    int u;
    int v;
    long long capacity;
    long long cost;
};

// A max flow has minimum cost exactly when its residual network has no negative-cost cycle.
bool residual_has_negative_cycle(int n, const std::vector<Arc>& arcs, const MinCostFlow& f, const std::vector<int>& ids) {
    std::vector<std::tuple<int, int, long long>> residual;
    for (std::size_t i = 0; i < arcs.size(); ++i) {
        const long long used = f.flow(ids[i]);
        if (used < arcs[i].capacity) residual.emplace_back(arcs[i].u, arcs[i].v, arcs[i].cost);
        if (used > 0) residual.emplace_back(arcs[i].v, arcs[i].u, -arcs[i].cost);
    }
    std::vector<long long> distance(static_cast<std::size_t>(n), 0);
    for (int round = 0; round < n; ++round) {
        bool changed = false;
        for (const auto& [u, v, c] : residual) {
            if (distance[u] + c < distance[v]) {
                distance[v] = distance[u] + c;
                changed = true;
            }
        }
        if (!changed) return false;
    }
    return true;
}

}

TEST_CASE("min-cost flow: small example and limits") {
    MinCostFlow f(4);
    f.add_edge(0, 1, 2, 1);
    f.add_edge(0, 2, 1, 2);
    f.add_edge(1, 2, 1, 1);
    f.add_edge(1, 3, 1, 3);
    f.add_edge(2, 3, 2, 1);
    CHECK(f.solve(0, 3) == std::pair<long long, long long>{3, 10});
    MinCostFlow g(4);
    g.add_edge(0, 1, 2, 1);
    g.add_edge(0, 2, 1, 2);
    g.add_edge(1, 2, 1, 1);
    g.add_edge(1, 3, 1, 3);
    g.add_edge(2, 3, 2, 1);
    CHECK(g.solve(0, 3, 1) == std::pair<long long, long long>{1, 3});
}

TEST_CASE("min-cost flow is a maximum flow with no negative residual cycle") {
    std::mt19937_64 rng(11301);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 9);
        const int m = static_cast<int>(rng() % 25);
        std::vector<Arc> arcs;
        for (int i = 0; i < m; ++i) {
            int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            // Forward edges (u < v) cost −5 .. 10; every cycle needs a backward edge, which costs at least 5n, so the
            // network has no negative cycle.
            const long long cost = u < v ? static_cast<long long>(rng() % 16) - 5 : 5LL * n + static_cast<long long>(rng() % 11);
            arcs.push_back({u, v, static_cast<long long>(rng() % 5), cost});
        }
        MinCostFlow f(n);
        FlowNetwork g(n);
        std::vector<int> ids;
        for (const Arc& a : arcs) {
            ids.push_back(f.add_edge(a.u, a.v, a.capacity, a.cost));
            g.add_edge(a.u, a.v, a.capacity);
        }
        const auto [flow, cost] = f.solve(0, n - 1);
        REQUIRE(flow == dinic(g, 0, n - 1));
        long long recomputed = 0;
        for (std::size_t i = 0; i < arcs.size(); ++i) {
            REQUIRE(f.flow(ids[i]) >= 0);
            REQUIRE(f.flow(ids[i]) <= arcs[i].capacity);
            recomputed += f.flow(ids[i]) * arcs[i].cost;
        }
        REQUIRE(recomputed == cost);
        REQUIRE_FALSE(residual_has_negative_cycle(n, arcs, f, ids));
    }
}

TEST_CASE("assignment by flow matches trying every permutation") {
    std::mt19937_64 rng(11302);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 6);
        std::vector<std::vector<long long>> cost(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n)));
        for (auto& row : cost) {
            for (auto& c : row) c = static_cast<long long>(rng() % 41) - 20;
        }
        std::vector<int> order(static_cast<std::size_t>(n));
        std::iota(order.begin(), order.end(), 0);
        long long best = LLONG_MAX;
        do {
            long long total = 0;
            for (int i = 0; i < n; ++i) total += cost[i][order[i]];
            best = std::min(best, total);
        } while (std::next_permutation(order.begin(), order.end()));
        REQUIRE(assignment_by_flow(cost) == best);
    }
}
