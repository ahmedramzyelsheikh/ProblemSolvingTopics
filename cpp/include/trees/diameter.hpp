#pragma once

#include <algorithm>
#include <cstddef>
#include <stack>
#include <stdexcept>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::trees {

using WeightedAdjacency = std::vector<std::vector<std::pair<int, long long>>>;

inline WeightedAdjacency unit_weights(const Adjacency& adjacency) {
    WeightedAdjacency weighted(adjacency.size());
    for (std::size_t u = 0; u < adjacency.size(); ++u)
        for (int v : adjacency[u]) weighted[u].push_back({v, 1});
    return weighted;
}

inline std::vector<long long> distances_from(const WeightedAdjacency& adjacency, int source, std::vector<int>* parent_out = nullptr) {
    std::vector<long long> distance(adjacency.size(), -1);
    std::vector<int> parent(adjacency.size(), -1);
    std::stack<int> pending;
    distance[static_cast<std::size_t>(source)] = 0;
    pending.push(source);
    while (!pending.empty()) {
        const int u = pending.top();
        pending.pop();
        for (const auto& [v, w] : adjacency[static_cast<std::size_t>(u)]) {
            if (v == parent[static_cast<std::size_t>(u)]) continue;
            if (w < 0) throw std::invalid_argument("edge weights must be non-negative");
            parent[static_cast<std::size_t>(v)] = u;
            distance[static_cast<std::size_t>(v)] = distance[static_cast<std::size_t>(u)] + w;
            pending.push(v);
        }
    }
    if (parent_out != nullptr) *parent_out = std::move(parent);
    return distance;
}

struct Diameter {
    long long length;
    std::vector<int> path;
};

inline Diameter tree_diameter(const WeightedAdjacency& adjacency) {
    if (adjacency.empty()) throw std::invalid_argument("empty tree");
    const auto from_zero = distances_from(adjacency, 0);
    const int a = static_cast<int>(std::max_element(from_zero.begin(), from_zero.end()) - from_zero.begin());
    std::vector<int> parent;
    const auto from_a = distances_from(adjacency, a, &parent);
    const int b = static_cast<int>(std::max_element(from_a.begin(), from_a.end()) - from_a.begin());
    Diameter result{from_a[static_cast<std::size_t>(b)], {}};
    for (int v = b; v != -1; v = parent[static_cast<std::size_t>(v)]) result.path.push_back(v);
    return result;
}

inline std::vector<long long> eccentricities(const WeightedAdjacency& adjacency) {
    const auto diameter = tree_diameter(adjacency);
    const auto from_a = distances_from(adjacency, diameter.path.back());
    const auto from_b = distances_from(adjacency, diameter.path.front());
    std::vector<long long> result(adjacency.size());
    for (std::size_t v = 0; v < adjacency.size(); ++v) result[v] = std::max(from_a[v], from_b[v]);
    return result;
}

inline std::vector<int> tree_centers(const Adjacency& adjacency) {
    const std::size_t n = adjacency.size();
    if (n == 0) throw std::invalid_argument("empty tree");
    if (n == 1) return {0};
    std::vector<int> degree(n);
    std::vector<int> layer;
    for (std::size_t v = 0; v < n; ++v) {
        degree[v] = static_cast<int>(adjacency[v].size());
        if (degree[v] == 1) layer.push_back(static_cast<int>(v));
    }
    std::size_t remaining = n;
    while (remaining > 2) {
        remaining -= layer.size();
        std::vector<int> next;
        for (int leaf : layer) {
            for (int v : adjacency[static_cast<std::size_t>(leaf)]) {
                if (--degree[static_cast<std::size_t>(v)] == 1) next.push_back(v);
            }
        }
        layer = std::move(next);
    }
    std::sort(layer.begin(), layer.end());
    return layer;
}

}
