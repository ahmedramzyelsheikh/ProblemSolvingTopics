#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "flows/bipartite_matching.hpp"
#include "flows/general_matching.hpp"

using namespace ps::flows;

namespace {

int brute(int n, const std::vector<std::vector<char>>& edge) {
    std::vector<int> best(static_cast<std::size_t>(1) << n, 0);
    for (int mask = 1; mask < (1 << n); ++mask) {
        int v = 0;
        while (!(mask >> v & 1)) ++v;
        const int rest = mask & ~(1 << v);
        best[mask] = best[rest];
        for (int u = v + 1; u < n; ++u) {
            if ((rest >> u & 1) && edge[v][u]) best[mask] = std::max(best[mask], 1 + best[rest & ~(1 << u)]);
        }
    }
    return best[(1 << n) - 1];
}

}

TEST_CASE("blossom algorithm on an odd cycle with a tail") {
    // Pentagon 0-1-2-3-4-0 plus 2-5: a perfect matching exists only through a blossom.
    std::vector<std::vector<int>> adjacency{{1, 4}, {0, 2}, {1, 3, 5}, {2, 4}, {3, 0}, {2}};
    const std::vector<int> match = general_matching(6, adjacency);
    CHECK(matching_size(match) == 3);
}

TEST_CASE("blossom algorithm matches a bitmask DP on random graphs") {
    std::mt19937_64 rng(11701);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 12);
        std::vector<std::vector<char>> edge(static_cast<std::size_t>(n), std::vector<char>(static_cast<std::size_t>(n), 0));
        std::vector<std::vector<int>> adjacency(static_cast<std::size_t>(n));
        const unsigned density = 1 + static_cast<unsigned>(rng() % 4);
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (rng() % 5 < density) {
                    edge[u][v] = edge[v][u] = 1;
                    adjacency[u].push_back(v);
                    adjacency[v].push_back(u);
                }
            }
        }
        const std::vector<int> match = general_matching(n, adjacency);
        for (int v = 0; v < n; ++v) {
            if (match[v] < 0) continue;
            REQUIRE(match[match[v]] == v);
            REQUIRE(edge[v][match[v]]);
        }
        REQUIRE(matching_size(match) == brute(n, edge));
    }
}

TEST_CASE("on bipartite graphs the blossom algorithm agrees with Hopcroft-Karp") {
    std::mt19937_64 rng(11702);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const int left = 1 + static_cast<int>(rng() % 60);
        const int right = 1 + static_cast<int>(rng() % 60);
        std::vector<std::vector<int>> bipartite(static_cast<std::size_t>(left));
        std::vector<std::vector<int>> adjacency(static_cast<std::size_t>(left + right));
        const int edges = static_cast<int>(rng() % 300);
        for (int i = 0; i < edges; ++i) {
            const int u = static_cast<int>(rng() % static_cast<unsigned>(left));
            const int v = static_cast<int>(rng() % static_cast<unsigned>(right));
            bipartite[u].push_back(v);
            adjacency[u].push_back(left + v);
            adjacency[left + v].push_back(u);
        }
        REQUIRE(matching_size(general_matching(left + right, adjacency)) == hopcroft_karp(left, right, bipartite).size);
    }
}
