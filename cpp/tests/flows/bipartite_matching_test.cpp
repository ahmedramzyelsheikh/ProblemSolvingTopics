#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "flows/bipartite_matching.hpp"

using namespace ps::flows;

namespace {

int brute_matching(int left, int right, const std::vector<std::vector<int>>& adjacency) {
    std::vector<int> best(static_cast<std::size_t>(1) << right, 0);
    for (int u = 0; u < left; ++u) {
        std::vector<int> next = best;
        for (int mask = 0; mask < (1 << right); ++mask) {
            for (int v : adjacency[u]) {
                if (!(mask >> v & 1)) next[mask | 1 << v] = std::max(next[mask | 1 << v], best[mask] + 1);
            }
        }
        best.swap(next);
    }
    return *std::max_element(best.begin(), best.end());
}

void check_matching(int left, int right, const std::vector<std::vector<int>>& adjacency, const BipartiteMatching& m) {
    int count = 0;
    for (int u = 0; u < left; ++u) {
        const int v = m.match_left[u];
        if (v < 0) continue;
        ++count;
        REQUIRE(std::find(adjacency[u].begin(), adjacency[u].end(), v) != adjacency[u].end());
        REQUIRE(m.match_right[v] == u);
    }
    for (int v = 0; v < right; ++v) {
        if (m.match_right[v] >= 0) REQUIRE(m.match_left[m.match_right[v]] == v);
    }
    REQUIRE(count == m.size);
}

}

TEST_CASE("Kuhn and Hopcroft-Karp find maximum matchings; König gives a cover of the same size") {
    std::mt19937_64 rng(11401);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int left = static_cast<int>(rng() % 8);
        const int right = static_cast<int>(rng() % 8);
        std::vector<std::vector<int>> adjacency(static_cast<std::size_t>(left));
        if (right > 0) {
            for (auto& list : adjacency) {
                for (int v = 0; v < right; ++v) {
                    if (rng() % 3 == 0) list.push_back(v);
                }
            }
        }
        const int expected = brute_matching(left, right, adjacency);
        const BipartiteMatching a = kuhn_matching(left, right, adjacency);
        const BipartiteMatching b = hopcroft_karp(left, right, adjacency);
        REQUIRE(a.size == expected);
        REQUIRE(b.size == expected);
        check_matching(left, right, adjacency, a);
        check_matching(left, right, adjacency, b);
        const auto [cover_left, cover_right] = minimum_vertex_cover(left, right, adjacency, b);
        REQUIRE(static_cast<int>(cover_left.size() + cover_right.size()) == expected);
        std::vector<char> in_left(static_cast<std::size_t>(left), 0);
        std::vector<char> in_right(static_cast<std::size_t>(right), 0);
        for (int u : cover_left) in_left[u] = 1;
        for (int v : cover_right) in_right[v] = 1;
        for (int u = 0; u < left; ++u) {
            for (int v : adjacency[u]) REQUIRE((in_left[u] || in_right[v]));
        }
    }
}

TEST_CASE("Hopcroft-Karp on a larger random graph agrees with Kuhn") {
    std::mt19937_64 rng(11402);
    for (int iteration = 0; iteration < 30; ++iteration) {
        const int left = 1 + static_cast<int>(rng() % 300);
        const int right = 1 + static_cast<int>(rng() % 300);
        std::vector<std::vector<int>> adjacency(static_cast<std::size_t>(left));
        const int edges = static_cast<int>(rng() % 2000);
        for (int i = 0; i < edges; ++i) adjacency[rng() % static_cast<unsigned>(left)].push_back(static_cast<int>(rng() % static_cast<unsigned>(right)));
        REQUIRE(hopcroft_karp(left, right, adjacency).size == kuhn_matching(left, right, adjacency).size);
    }
}
