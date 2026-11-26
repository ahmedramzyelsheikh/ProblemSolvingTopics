#pragma once

#include <cstdint>
#include <random>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graph_algorithms::testing {

inline graphs::EdgeList random_edge_list(int n, int m, std::mt19937_64& rng) {
    graphs::EdgeList edges;
    for (int i = 0; i < m; ++i)
        edges.push_back({static_cast<int>(rng() % static_cast<std::uint64_t>(n)), static_cast<int>(rng() % static_cast<std::uint64_t>(n))});
    return edges;
}

inline std::vector<std::vector<bool>> reach(int n, const graphs::EdgeList& edges, bool directed, int skip_edge = -1, int skip_vertex = -1) {
    const auto size = static_cast<std::size_t>(n);
    std::vector<std::vector<bool>> r(size, std::vector<bool>(size, false));
    for (std::size_t v = 0; v < size; ++v) r[v][v] = static_cast<int>(v) != skip_vertex;
    for (std::size_t id = 0; id < edges.size(); ++id) {
        if (static_cast<int>(id) == skip_edge) continue;
        const auto [u, v] = edges[id];
        if (u == skip_vertex || v == skip_vertex) continue;
        r[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] = true;
        if (!directed) r[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)] = true;
    }
    for (std::size_t k = 0; k < size; ++k)
        for (std::size_t i = 0; i < size; ++i)
            for (std::size_t j = 0; j < size; ++j)
                if (r[i][k] && r[k][j]) r[i][j] = true;
    return r;
}

inline int count_components(int n, const std::vector<std::vector<bool>>& r, int skip_vertex = -1) {
    std::vector<bool> seen(static_cast<std::size_t>(n), false);
    int count = 0;
    for (int v = 0; v < n; ++v) {
        if (v == skip_vertex || seen[static_cast<std::size_t>(v)]) continue;
        ++count;
        for (int u = 0; u < n; ++u)
            if (r[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)]) seen[static_cast<std::size_t>(u)] = true;
    }
    return count;
}

}
