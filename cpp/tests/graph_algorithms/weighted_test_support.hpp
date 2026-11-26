#pragma once

#include <algorithm>
#include <cstdint>
#include <random>
#include <vector>

#include "graph_algorithms/weighted.hpp"

namespace ps::graph_algorithms::testing {

inline std::vector<WeightedEdge> random_weighted_edges(int n, int m, long long low, long long high, std::mt19937_64& rng) {
    std::vector<WeightedEdge> edges;
    const auto span = static_cast<std::uint64_t>(high - low + 1);
    for (int i = 0; i < m; ++i) {
        edges.push_back({static_cast<int>(rng() % static_cast<std::uint64_t>(n)), static_cast<int>(rng() % static_cast<std::uint64_t>(n)),
                         low + static_cast<long long>(rng() % span)});
    }
    return edges;
}

inline std::vector<std::vector<long long>> relax_all_pairs(int n, const std::vector<WeightedEdge>& edges) {
    const auto size = static_cast<std::size_t>(n);
    std::vector<std::vector<long long>> d(size, std::vector<long long>(size, kUnreachable));
    for (std::size_t s = 0; s < size; ++s) {
        d[s][s] = 0;
        for (int round = 0; round < n; ++round)
            for (const auto& e : edges) {
                const long long du = d[s][static_cast<std::size_t>(e.from)];
                if (du != kUnreachable && du + e.weight < d[s][static_cast<std::size_t>(e.to)]) d[s][static_cast<std::size_t>(e.to)] = du + e.weight;
            }
    }
    return d;
}

inline std::vector<std::vector<bool>> reachability(int n, const std::vector<WeightedEdge>& edges) {
    const auto size = static_cast<std::size_t>(n);
    std::vector<std::vector<bool>> r(size, std::vector<bool>(size, false));
    for (std::size_t v = 0; v < size; ++v) r[v][v] = true;
    for (const auto& e : edges) r[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)] = true;
    for (std::size_t k = 0; k < size; ++k)
        for (std::size_t i = 0; i < size; ++i)
            for (std::size_t j = 0; j < size; ++j)
                if (r[i][k] && r[k][j]) r[i][j] = true;
    return r;
}

inline std::vector<bool> on_negative_cycle(int n, const std::vector<WeightedEdge>& edges) {
    const auto size = static_cast<std::size_t>(n);
    std::vector<std::vector<long long>> d(size, std::vector<long long>(size, kUnreachable));
    for (const auto& e : edges) {
        auto& x = d[static_cast<std::size_t>(e.from)][static_cast<std::size_t>(e.to)];
        x = std::min(x, e.weight);
    }
    std::vector<bool> result(size, false);
    for (std::size_t s = 0; s < size; ++s) {
        std::vector<long long> walk(size, kUnreachable);
        walk[s] = 0;
        for (int step = 0; step < 2 * n + 2; ++step) {
            std::vector<long long> next(size, kUnreachable);
            for (std::size_t u = 0; u < size; ++u) {
                if (walk[u] == kUnreachable) continue;
                for (std::size_t v = 0; v < size; ++v) {
                    if (d[u][v] == kUnreachable) continue;
                    next[v] = std::min(next[v], walk[u] + d[u][v]);
                }
            }
            walk = next;
            if (walk[s] != kUnreachable && walk[s] < 0) result[s] = true;
        }
    }
    return result;
}

}
