#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs {

inline std::optional<std::vector<int>> find_directed_cycle(const Graph& graph) {
    const std::size_t n = graph.size();
    std::vector<int> state(n, 0);
    std::vector<int> parent(n, -1);
    std::vector<std::size_t> next(n, 0);
    std::vector<int> path;
    for (std::size_t root = 0; root < n; ++root) {
        if (state[root] != 0) continue;
        state[root] = 1;
        path.push_back(static_cast<int>(root));
        while (!path.empty()) {
            const int u = path.back();
            const auto su = static_cast<std::size_t>(u);
            if (next[su] < graph[su].size()) {
                const int v = graph[su][next[su]++];
                const auto sv = static_cast<std::size_t>(v);
                if (state[sv] == 1) {
                    std::vector<int> cycle;
                    for (int x = u; x != v; x = parent[static_cast<std::size_t>(x)]) cycle.push_back(x);
                    cycle.push_back(v);
                    std::reverse(cycle.begin(), cycle.end());
                    return cycle;
                }
                if (state[sv] == 0) {
                    state[sv] = 1;
                    parent[sv] = u;
                    path.push_back(v);
                }
            } else {
                state[su] = 2;
                path.pop_back();
            }
        }
    }
    return std::nullopt;
}

inline std::optional<std::vector<int>> find_undirected_cycle(int n, const EdgeList& edges) {
    std::vector<std::vector<std::pair<int, int>>> adjacency(static_cast<std::size_t>(n));
    for (std::size_t id = 0; id < edges.size(); ++id) {
        const auto [u, v] = edges[id];
        check_vertex(n, u);
        check_vertex(n, v);
        if (u == v) return std::vector<int>{u};
        adjacency[static_cast<std::size_t>(u)].push_back({v, static_cast<int>(id)});
        adjacency[static_cast<std::size_t>(v)].push_back({u, static_cast<int>(id)});
    }
    std::vector<int> parent(static_cast<std::size_t>(n), -1);
    std::vector<int> parent_edge(static_cast<std::size_t>(n), -1);
    std::vector<int> depth(static_cast<std::size_t>(n), -1);
    std::vector<std::size_t> next(static_cast<std::size_t>(n), 0);
    std::vector<int> path;
    for (int root = 0; root < n; ++root) {
        if (depth[static_cast<std::size_t>(root)] != -1) continue;
        depth[static_cast<std::size_t>(root)] = 0;
        path.push_back(root);
        while (!path.empty()) {
            const int u = path.back();
            const auto su = static_cast<std::size_t>(u);
            if (next[su] == adjacency[su].size()) {
                path.pop_back();
                continue;
            }
            const auto [v, id] = adjacency[su][next[su]++];
            const auto sv = static_cast<std::size_t>(v);
            if (id == parent_edge[su]) continue;
            if (depth[sv] == -1) {
                depth[sv] = depth[su] + 1;
                parent[sv] = u;
                parent_edge[sv] = id;
                path.push_back(v);
                continue;
            }
            if (depth[sv] > depth[su]) continue;
            std::vector<int> cycle;
            for (int x = u; x != v; x = parent[static_cast<std::size_t>(x)]) cycle.push_back(x);
            cycle.push_back(v);
            std::reverse(cycle.begin(), cycle.end());
            return cycle;
        }
    }
    return std::nullopt;
}

}
