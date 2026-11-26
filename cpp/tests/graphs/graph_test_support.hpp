#pragma once

#include <algorithm>
#include <cstdint>
#include <random>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs::testing {

inline EdgeList random_edges(int n, int m, std::mt19937_64& rng) {
    EdgeList edges;
    for (int i = 0; i < m; ++i) {
        edges.push_back({static_cast<int>(rng() % static_cast<std::uint64_t>(n)), static_cast<int>(rng() % static_cast<std::uint64_t>(n))});
    }
    return edges;
}

inline std::vector<std::vector<int>> floyd_warshall(const Graph& graph) {
    const std::size_t n = graph.size();
    const int inf = 1 << 29;
    std::vector<std::vector<int>> d(n, std::vector<int>(n, inf));
    for (std::size_t v = 0; v < n; ++v) {
        d[v][v] = 0;
        for (int u : graph[v]) d[v][static_cast<std::size_t>(u)] = std::min(d[v][static_cast<std::size_t>(u)], 1);
    }
    for (std::size_t k = 0; k < n; ++k)
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
    for (auto& row : d)
        for (auto& x : row)
            if (x >= inf) x = -1;
    return d;
}

inline bool has_edge(const Graph& graph, int u, int v) {
    const auto& list = graph[static_cast<std::size_t>(u)];
    return std::find(list.begin(), list.end(), v) != list.end();
}

}
