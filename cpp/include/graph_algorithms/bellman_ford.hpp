#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <queue>
#include <vector>

#include "graph_algorithms/weighted.hpp"

namespace ps::graph_algorithms {

struct BellmanFordResult {
    std::vector<long long> distance;
    std::vector<int> parent;
    bool negative_cycle;
};

inline BellmanFordResult bellman_ford(int n, const std::vector<WeightedEdge>& edges, int source) {
    const auto size = static_cast<std::size_t>(n);
    BellmanFordResult result{std::vector<long long>(size, kUnreachable), std::vector<int>(size, -1), false};
    result.distance[static_cast<std::size_t>(source)] = 0;
    for (int round = 0; round + 1 < n; ++round) {
        bool changed = false;
        for (const auto& e : edges) {
            const long long du = result.distance[static_cast<std::size_t>(e.from)];
            if (du == kUnreachable) continue;
            auto& dv = result.distance[static_cast<std::size_t>(e.to)];
            if (du + e.weight < dv) {
                dv = du + e.weight;
                result.parent[static_cast<std::size_t>(e.to)] = e.from;
                changed = true;
            }
        }
        if (!changed) break;
    }
    std::vector<std::vector<int>> out(size);
    std::queue<int> spread;
    std::vector<bool> marked(size, false);
    for (const auto& e : edges) {
        out[static_cast<std::size_t>(e.from)].push_back(e.to);
        const long long du = result.distance[static_cast<std::size_t>(e.from)];
        if (du == kUnreachable || du == kNegativeInfinity) continue;
        if (du + e.weight < result.distance[static_cast<std::size_t>(e.to)] && !marked[static_cast<std::size_t>(e.to)]) {
            marked[static_cast<std::size_t>(e.to)] = true;
            spread.push(e.to);
        }
    }
    result.negative_cycle = !spread.empty();
    while (!spread.empty()) {
        const int u = spread.front();
        spread.pop();
        result.distance[static_cast<std::size_t>(u)] = kNegativeInfinity;
        for (int v : out[static_cast<std::size_t>(u)]) {
            if (marked[static_cast<std::size_t>(v)]) continue;
            marked[static_cast<std::size_t>(v)] = true;
            spread.push(v);
        }
    }
    return result;
}

inline std::optional<std::vector<int>> find_negative_cycle(int n, const std::vector<WeightedEdge>& edges) {
    const auto size = static_cast<std::size_t>(n);
    std::vector<long long> distance(size, 0);
    std::vector<int> parent(size, -1);
    int last = -1;
    for (int round = 0; round < n; ++round) {
        last = -1;
        for (const auto& e : edges) {
            if (distance[static_cast<std::size_t>(e.from)] + e.weight < distance[static_cast<std::size_t>(e.to)]) {
                distance[static_cast<std::size_t>(e.to)] = distance[static_cast<std::size_t>(e.from)] + e.weight;
                parent[static_cast<std::size_t>(e.to)] = e.from;
                last = e.to;
            }
        }
        if (last == -1) return std::nullopt;
    }
    int v = last;
    for (int i = 0; i < n; ++i) v = parent[static_cast<std::size_t>(v)];
    std::vector<int> cycle{v};
    for (int u = parent[static_cast<std::size_t>(v)]; u != v; u = parent[static_cast<std::size_t>(u)]) cycle.push_back(u);
    std::reverse(cycle.begin(), cycle.end());
    return cycle;
}

}
