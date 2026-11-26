#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

#include "graph_algorithms/weighted.hpp"

namespace ps::graph_algorithms {

struct AllPairs {
    std::vector<std::vector<long long>> distance;
    std::vector<std::vector<int>> next;
};

inline AllPairs floyd_warshall(int n, const std::vector<WeightedEdge>& edges) {
    const auto size = static_cast<std::size_t>(n);
    AllPairs result{std::vector<std::vector<long long>>(size, std::vector<long long>(size, kUnreachable)),
                    std::vector<std::vector<int>>(size, std::vector<int>(size, -1))};
    auto& d = result.distance;
    auto& next = result.next;
    for (std::size_t v = 0; v < size; ++v) {
        d[v][v] = 0;
        next[v][v] = static_cast<int>(v);
    }
    for (const auto& e : edges) {
        const auto u = static_cast<std::size_t>(e.from);
        const auto v = static_cast<std::size_t>(e.to);
        if (e.weight < d[u][v]) {
            d[u][v] = e.weight;
            next[u][v] = e.to;
        }
    }
    for (std::size_t k = 0; k < size; ++k)
        for (std::size_t i = 0; i < size; ++i) {
            if (d[i][k] == kUnreachable) continue;
            for (std::size_t j = 0; j < size; ++j) {
                if (d[k][j] == kUnreachable) continue;
                if (d[i][k] + d[k][j] < d[i][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    std::vector<bool> on_negative_cycle(size, false);
    for (std::size_t k = 0; k < size; ++k) on_negative_cycle[k] = d[k][k] < 0;
    for (std::size_t i = 0; i < size; ++i)
        for (std::size_t j = 0; j < size; ++j)
            for (std::size_t k = 0; k < size; ++k) {
                if (!on_negative_cycle[k] || d[i][k] == kUnreachable || d[k][j] == kUnreachable) continue;
                d[i][j] = kNegativeInfinity;
                next[i][j] = -1;
                break;
            }
    return result;
}

inline std::vector<int> all_pairs_path(const AllPairs& pairs, int from, int to) {
    const auto& d = pairs.distance[static_cast<std::size_t>(from)][static_cast<std::size_t>(to)];
    if (d == kUnreachable || d == kNegativeInfinity) return {};
    std::vector<int> path{from};
    for (int v = from; v != to;) {
        v = pairs.next[static_cast<std::size_t>(v)][static_cast<std::size_t>(to)];
        path.push_back(v);
    }
    return path;
}

inline std::vector<std::vector<bool>> transitive_closure(std::vector<std::vector<bool>> reach) {
    const std::size_t n = reach.size();
    for (std::size_t v = 0; v < n; ++v) reach[v][v] = true;
    for (std::size_t k = 0; k < n; ++k)
        for (std::size_t i = 0; i < n; ++i) {
            if (!reach[i][k]) continue;
            for (std::size_t j = 0; j < n; ++j)
                if (reach[k][j]) reach[i][j] = true;
        }
    return reach;
}

}
