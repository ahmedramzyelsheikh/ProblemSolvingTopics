#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <queue>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs {

inline std::optional<std::vector<int>> kahn_topological_order(const Graph& dag) {
    auto degree = in_degrees(dag);
    std::queue<int> ready;
    for (std::size_t v = 0; v < dag.size(); ++v)
        if (degree[v] == 0) ready.push(static_cast<int>(v));
    std::vector<int> order;
    while (!ready.empty()) {
        const int u = ready.front();
        ready.pop();
        order.push_back(u);
        for (int v : dag[static_cast<std::size_t>(u)])
            if (--degree[static_cast<std::size_t>(v)] == 0) ready.push(v);
    }
    if (order.size() != dag.size()) return std::nullopt;
    return order;
}

inline std::optional<std::vector<int>> smallest_topological_order(const Graph& dag) {
    auto degree = in_degrees(dag);
    std::priority_queue<int, std::vector<int>, std::greater<>> ready;
    for (std::size_t v = 0; v < dag.size(); ++v)
        if (degree[v] == 0) ready.push(static_cast<int>(v));
    std::vector<int> order;
    while (!ready.empty()) {
        const int u = ready.top();
        ready.pop();
        order.push_back(u);
        for (int v : dag[static_cast<std::size_t>(u)])
            if (--degree[static_cast<std::size_t>(v)] == 0) ready.push(v);
    }
    if (order.size() != dag.size()) return std::nullopt;
    return order;
}

inline std::optional<std::vector<int>> dfs_topological_order(const Graph& dag) {
    const std::size_t n = dag.size();
    std::vector<int> state(n, 0);
    std::vector<std::size_t> next(n, 0);
    std::vector<int> postorder;
    std::vector<int> path;
    for (std::size_t root = 0; root < n; ++root) {
        if (state[root] != 0) continue;
        state[root] = 1;
        path.push_back(static_cast<int>(root));
        while (!path.empty()) {
            const auto u = static_cast<std::size_t>(path.back());
            if (next[u] < dag[u].size()) {
                const int v = dag[u][next[u]++];
                const auto sv = static_cast<std::size_t>(v);
                if (state[sv] == 1) return std::nullopt;
                if (state[sv] == 0) {
                    state[sv] = 1;
                    path.push_back(v);
                }
            } else {
                state[u] = 2;
                postorder.push_back(static_cast<int>(u));
                path.pop_back();
            }
        }
    }
    std::reverse(postorder.begin(), postorder.end());
    return postorder;
}

}
