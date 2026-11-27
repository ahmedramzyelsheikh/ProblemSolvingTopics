#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

#include "advanced_trees/centroid_decomposition.hpp"

using namespace ps::advanced_trees;

namespace {

Adjacency random_tree(int n, std::mt19937_64& rng) {
    std::vector<int> label(static_cast<std::size_t>(n));
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin(), label.end(), rng);
    Adjacency adjacency(static_cast<std::size_t>(n));
    for (int v = 1; v < n; ++v) {
        const int p = rng() % 3 == 0 ? v - 1 : static_cast<int>(rng() % static_cast<unsigned>(v));
        adjacency[label[v]].push_back(label[p]);
        adjacency[label[p]].push_back(label[v]);
    }
    return adjacency;
}

std::vector<int> distances_from(const Adjacency& adjacency, int source) {
    std::vector<int> dist(adjacency.size(), -1);
    std::queue<int> pending;
    dist[source] = 0;
    pending.push(source);
    while (!pending.empty()) {
        const int u = pending.front();
        pending.pop();
        for (int v : adjacency[u]) {
            if (dist[v] < 0) {
                dist[v] = dist[u] + 1;
                pending.push(v);
            }
        }
    }
    return dist;
}

}

TEST_CASE("centroid decomposition has logarithmic depth and true distances") {
    std::mt19937_64 rng(811);
    for (int iteration = 0; iteration < 80; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 80);
        const auto adjacency = random_tree(n, rng);
        const CentroidDecomposition cd(adjacency);
        std::vector<int> component(static_cast<std::size_t>(n), 0);
        for (int v = 0; v < n; ++v) {
            const auto& list = cd.ancestors(v);
            REQUIRE(list.back().first == v);
            REQUIRE(list.back().second == 0);
            REQUIRE(static_cast<int>(list.size()) == cd.level(v) + 1);
            REQUIRE((1 << (list.size() - 1)) <= n);
            const auto dist = distances_from(adjacency, v);
            for (std::size_t i = 0; i < list.size(); ++i) {
                REQUIRE(dist[list[i].first] == list[i].second);
                ++component[list[i].first];
                if (i > 0) REQUIRE(cd.parent(list[i].first) == list[i - 1].first);
            }
        }
        for (int c = 0; c < n; ++c) {
            if (cd.parent(c) >= 0) REQUIRE(2 * component[c] <= component[cd.parent(c)]);
        }
        REQUIRE(component[cd.root()] == n);
    }
}

TEST_CASE("paths of a fixed length and nearest marked vertex") {
    std::mt19937_64 rng(812);
    for (int iteration = 0; iteration < 80; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        const auto adjacency = random_tree(n, rng);
        std::vector<std::vector<int>> dist;
        for (int v = 0; v < n; ++v) dist.push_back(distances_from(adjacency, v));
        for (int length = 1; length <= 6; ++length) {
            long long expected = 0;
            for (int u = 0; u < n; ++u) {
                for (int v = u + 1; v < n; ++v) expected += dist[u][v] == length ? 1 : 0;
            }
            REQUIRE(count_paths_of_length(adjacency, length) == expected);
        }
        NearestMarked nearest(adjacency);
        std::vector<int> marked;
        for (int step = 0; step < 60; ++step) {
            const int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            if (rng() % 2 == 0) {
                nearest.mark(v);
                marked.push_back(v);
            }
            int best = INT_MAX;
            for (int m : marked) best = std::min(best, dist[v][m]);
            REQUIRE(nearest.nearest(v) == (best == INT_MAX ? -1 : best));
        }
    }
    CHECK(count_paths_of_length(ps::trees::adjacency_from_edges(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}), 2) == 3);
}
