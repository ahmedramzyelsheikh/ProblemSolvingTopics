#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

#include "graph_algorithms/weighted.hpp"

namespace ps::graph_algorithms {

struct ShortestPaths {
    std::vector<long long> distance;
    std::vector<int> parent;
};

inline ShortestPaths dijkstra(const WeightedGraph& graph, int source) {
    const std::size_t n = graph.size();
    ShortestPaths result{std::vector<long long>(n, kUnreachable), std::vector<int>(n, -1)};
    using Item = std::pair<long long, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<>> heap;
    result.distance[static_cast<std::size_t>(source)] = 0;
    heap.push({0, source});
    while (!heap.empty()) {
        const auto [d, u] = heap.top();
        heap.pop();
        if (d != result.distance[static_cast<std::size_t>(u)]) continue;
        for (const auto& [v, w] : graph[static_cast<std::size_t>(u)]) {
            if (w < 0) throw std::invalid_argument("Dijkstra needs non-negative weights");
            const long long candidate = d + w;
            auto& dv = result.distance[static_cast<std::size_t>(v)];
            if (candidate >= dv) continue;
            dv = candidate;
            result.parent[static_cast<std::size_t>(v)] = u;
            heap.push({candidate, v});
        }
    }
    return result;
}

inline std::vector<long long> dijkstra_dense(const std::vector<std::vector<long long>>& weight, int source) {
    const std::size_t n = weight.size();
    std::vector<long long> distance(n, kUnreachable);
    std::vector<bool> done(n, false);
    distance[static_cast<std::size_t>(source)] = 0;
    for (std::size_t round = 0; round < n; ++round) {
        std::size_t u = n;
        for (std::size_t v = 0; v < n; ++v)
            if (!done[v] && distance[v] != kUnreachable && (u == n || distance[v] < distance[u])) u = v;
        if (u == n) break;
        done[u] = true;
        for (std::size_t v = 0; v < n; ++v) {
            if (weight[u][v] == kUnreachable) continue;
            if (weight[u][v] < 0) throw std::invalid_argument("Dijkstra needs non-negative weights");
            distance[v] = std::min(distance[v], distance[u] + weight[u][v]);
        }
    }
    return distance;
}

inline std::vector<int> path_to(const ShortestPaths& paths, int target) {
    if (paths.distance[static_cast<std::size_t>(target)] == kUnreachable) return {};
    std::vector<int> path;
    for (int v = target; v != -1; v = paths.parent[static_cast<std::size_t>(v)]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

}
