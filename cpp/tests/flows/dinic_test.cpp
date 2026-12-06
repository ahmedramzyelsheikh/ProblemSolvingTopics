#include <doctest/doctest.h>

#include <map>
#include <random>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

#include "flows/dinic.hpp"
#include "flows/edmonds_karp.hpp"

using namespace ps::flows;

TEST_CASE("Dinic agrees with Edmonds-Karp on random networks") {
    std::mt19937_64 rng(11101);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 25);
        const int m = static_cast<int>(rng() % 90);
        FlowNetwork a(n);
        FlowNetwork b(n);
        for (int i = 0; i < m; ++i) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            const long long c = rng() % 3 == 0 ? static_cast<long long>(rng() % 1'000'000'000) : static_cast<long long>(rng() % 10);
            a.add_edge(u, v, c);
            b.add_edge(u, v, c);
        }
        Dinic solver(a);
        const long long value = solver.max_flow(0, n - 1);
        REQUIRE(value == edmonds_karp(b, 0, n - 1));
        std::vector<long long> balance(static_cast<std::size_t>(n), 0);
        for (int id = 0; id < a.edge_count(); id += 2) {
            REQUIRE(a.flow(id) >= 0);
            REQUIRE(a.flow(id) <= a.capacity(id));
            balance[a.from(id)] -= a.flow(id);
            balance[a.to(id)] += a.flow(id);
        }
        for (int v = 1; v + 1 < n; ++v) REQUIRE(balance[v] == 0);
        REQUIRE(balance[n - 1] == value);
        // The final level graph cannot reach the sink, and the reachable side is a cut of capacity = value.
        REQUIRE(solver.levels()[n - 1] < 0);
        long long cut = 0;
        for (int id = 0; id < a.edge_count(); id += 2) {
            if (solver.levels()[a.from(id)] >= 0 && solver.levels()[a.to(id)] < 0) cut += a.capacity(id);
        }
        REQUIRE(cut == value);
    }
}

TEST_CASE("limited flow and edge-disjoint paths") {
    FlowNetwork g(2);
    g.add_edge(0, 1, 10);
    CHECK(Dinic(g).max_flow(0, 1, 4) == 4);
    CHECK(dinic(g, 0, 1) == 6);

    std::mt19937_64 rng(11102);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 8);
        std::vector<std::pair<int, int>> edges;
        const int m = static_cast<int>(rng() % 20);
        for (int i = 0; i < m; ++i) edges.emplace_back(static_cast<int>(rng() % static_cast<unsigned>(n)), static_cast<int>(rng() % static_cast<unsigned>(n)));
        FlowNetwork g2(n);
        for (const auto& [u, v] : edges) g2.add_edge(u, v, 1);
        const long long expected = edmonds_karp(g2, 0, n - 1);
        const auto paths = edge_disjoint_paths(n, edges, 0, n - 1);
        REQUIRE(static_cast<long long>(paths.size()) == expected);
        std::map<std::pair<int, int>, int> available;
        for (const auto& e : edges) ++available[e];
        for (const auto& path : paths) {
            REQUIRE(path.front() == 0);
            REQUIRE(path.back() == n - 1);
            for (std::size_t i = 0; i + 1 < path.size(); ++i) REQUIRE(--available[{path[i], path[i + 1]}] >= 0);
        }
    }
}
