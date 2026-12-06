#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <tuple>
#include <vector>

#include "flows/edmonds_karp.hpp"

using namespace ps::flows;

namespace {

using EdgeList = std::vector<std::tuple<int, int, long long>>;

// Max-flow min-cut theorem: the maximum flow equals the cheapest set S with source ∈ S, sink ∉ S.
long long brute_min_cut(int n, const EdgeList& edges, int source, int sink) {
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (!(mask >> source & 1) || (mask >> sink & 1)) continue;
        long long cut = 0;
        for (const auto& [u, v, c] : edges) {
            if ((mask >> u & 1) && !(mask >> v & 1)) cut += c;
        }
        best = std::min(best, cut);
    }
    return best;
}

EdgeList random_edges(std::mt19937_64& rng, int n, int m) {
    EdgeList edges;
    for (int i = 0; i < m; ++i) {
        const int u = static_cast<int>(rng() % static_cast<unsigned>(n));
        const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
        edges.emplace_back(u, v, static_cast<long long>(rng() % 6));
    }
    return edges;
}

void check_valid_flow(const FlowNetwork& g, int source, int sink, long long value) {
    std::vector<long long> balance(static_cast<std::size_t>(g.size()), 0);
    for (int id = 0; id < g.edge_count(); id += 2) {
        REQUIRE(g.flow(id) >= 0);
        REQUIRE(g.flow(id) <= g.capacity(id));
        balance[g.from(id)] -= g.flow(id);
        balance[g.to(id)] += g.flow(id);
    }
    for (int v = 0; v < g.size(); ++v) {
        if (v == source) REQUIRE(balance[v] == -value);
        else if (v == sink) REQUIRE(balance[v] == value);
        else REQUIRE(balance[v] == 0);
    }
}

}

TEST_CASE("Edmonds-Karp on the textbook network") {
    FlowNetwork g(6);
    g.add_edge(0, 1, 16);
    g.add_edge(0, 2, 13);
    g.add_edge(1, 2, 10);
    g.add_edge(2, 1, 4);
    g.add_edge(1, 3, 12);
    g.add_edge(3, 2, 9);
    g.add_edge(2, 4, 14);
    g.add_edge(4, 3, 7);
    g.add_edge(3, 5, 20);
    g.add_edge(4, 5, 4);
    CHECK(edmonds_karp(g, 0, 5) == 23);
    CHECK(edmonds_karp(g, 0, 5) == 0);
}

TEST_CASE("Edmonds-Karp equals the minimum cut and gives a valid, decomposable flow") {
    std::mt19937_64 rng(11001);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 6);
        const EdgeList edges = random_edges(rng, n, static_cast<int>(rng() % 14));
        FlowNetwork g(n);
        for (const auto& [u, v, c] : edges) g.add_edge(u, v, c);
        const long long value = edmonds_karp(g, 0, n - 1);
        REQUIRE(value == brute_min_cut(n, edges, 0, n - 1));
        check_valid_flow(g, 0, n - 1, value);
        long long decomposed = 0;
        for (const auto& [amount, path] : decompose_flow(g, 0, n - 1)) {
            REQUIRE(amount > 0);
            REQUIRE(path.front() == 0);
            REQUIRE(path.back() == n - 1);
            decomposed += amount;
        }
        REQUIRE(decomposed == value);
    }
}
