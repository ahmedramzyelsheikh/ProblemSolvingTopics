#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "graph_algorithms/bellman_ford.hpp"
#include "graph_algorithms/dijkstra.hpp"
#include "graph_algorithms/weighted.hpp"

namespace ps::graph_algorithms {

inline std::optional<std::vector<long long>> johnson_potentials(int n, const std::vector<WeightedEdge>& edges) {
    std::vector<WeightedEdge> extended = edges;
    for (int v = 0; v < n; ++v) extended.push_back({n, v, 0});
    const auto result = bellman_ford(n + 1, extended, n);
    if (result.negative_cycle) return std::nullopt;
    return std::vector<long long>(result.distance.begin(), result.distance.end() - 1);
}

inline std::optional<std::vector<std::vector<long long>>> johnson(int n, const std::vector<WeightedEdge>& edges) {
    const auto potential = johnson_potentials(n, edges);
    if (!potential) return std::nullopt;
    const auto& h = *potential;
    WeightedGraph reweighted(static_cast<std::size_t>(n));
    for (const auto& e : edges) {
        reweighted[static_cast<std::size_t>(e.from)].push_back(
            {e.to, e.weight + h[static_cast<std::size_t>(e.from)] - h[static_cast<std::size_t>(e.to)]});
    }
    std::vector<std::vector<long long>> distance(static_cast<std::size_t>(n));
    for (int s = 0; s < n; ++s) {
        auto row = dijkstra(reweighted, s).distance;
        for (std::size_t v = 0; v < row.size(); ++v) {
            if (row[v] != kUnreachable) row[v] += h[v] - h[static_cast<std::size_t>(s)];
        }
        distance[static_cast<std::size_t>(s)] = std::move(row);
    }
    return distance;
}

}
