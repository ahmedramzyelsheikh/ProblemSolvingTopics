#pragma once

#include <cstdint>
#include <random>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::trees::testing {

inline std::vector<std::pair<int, int>> random_tree_edges(int n, std::mt19937_64& rng) {
    std::vector<int> label(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) label[static_cast<std::size_t>(i)] = i;
    std::shuffle(label.begin(), label.end(), rng);
    std::vector<std::pair<int, int>> edges;
    for (int v = 1; v < n; ++v) {
        const int p = static_cast<int>(rng() % static_cast<std::uint64_t>(v));
        edges.push_back({label[static_cast<std::size_t>(p)], label[static_cast<std::size_t>(v)]});
    }
    return edges;
}

inline std::vector<std::vector<int>> all_pairs_distances(const Adjacency& adjacency) {
    const std::size_t n = adjacency.size();
    std::vector<std::vector<int>> d(n, std::vector<int>(n, 1 << 29));
    for (std::size_t v = 0; v < n; ++v) {
        d[v][v] = 0;
        for (int u : adjacency[v]) d[v][static_cast<std::size_t>(u)] = 1;
    }
    for (std::size_t k = 0; k < n; ++k)
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
    return d;
}

}
