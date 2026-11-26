#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

#include "graph_algorithms/bridges.hpp"

namespace ps::graph_algorithms {

struct VertexComponents {
    int count;
    std::vector<int> id;
};

inline VertexComponents two_edge_connected_components(int n, const EdgeList& edges) {
    const auto found = bridges_and_articulation_points(n, edges);
    std::vector<bool> is_bridge(edges.size(), false);
    for (int id : found.bridges) is_bridge[static_cast<std::size_t>(id)] = true;
    const auto graph = incidence(n, edges);
    VertexComponents result{0, std::vector<int>(static_cast<std::size_t>(n), -1)};
    std::vector<int> stack;
    for (int s = 0; s < n; ++s) {
        if (result.id[static_cast<std::size_t>(s)] != -1) continue;
        result.id[static_cast<std::size_t>(s)] = result.count;
        stack.push_back(s);
        while (!stack.empty()) {
            const int u = stack.back();
            stack.pop_back();
            for (const auto& [v, id] : graph.incident[static_cast<std::size_t>(u)]) {
                if (is_bridge[static_cast<std::size_t>(id)] || result.id[static_cast<std::size_t>(v)] != -1) continue;
                result.id[static_cast<std::size_t>(v)] = result.count;
                stack.push_back(v);
            }
        }
        ++result.count;
    }
    return result;
}

inline std::vector<std::vector<int>> biconnected_components(int n, const EdgeList& edges) {
    const auto graph = incidence(n, edges);
    const auto size = static_cast<std::size_t>(n);
    std::vector<int> tin(size, -1);
    std::vector<int> low(size, 0);
    std::vector<int> parent_edge(size, -1);
    std::vector<std::size_t> next(size, 0);
    std::vector<bool> used(edges.size(), false);
    std::vector<int> edge_stack;
    std::vector<std::vector<int>> blocks;
    for (std::size_t id = 0; id < edges.size(); ++id) {
        if (edges[id].first == edges[id].second) {
            blocks.push_back({static_cast<int>(id)});
            used[id] = true;
        }
    }
    int timer = 0;
    std::vector<int> path;
    for (int root = 0; root < n; ++root) {
        if (tin[static_cast<std::size_t>(root)] != -1) continue;
        tin[static_cast<std::size_t>(root)] = low[static_cast<std::size_t>(root)] = timer++;
        path.push_back(root);
        while (!path.empty()) {
            const int u = path.back();
            const auto su = static_cast<std::size_t>(u);
            if (next[su] < graph.incident[su].size()) {
                const auto [v, id] = graph.incident[su][next[su]++];
                const auto sv = static_cast<std::size_t>(v);
                if (id == parent_edge[su] || used[static_cast<std::size_t>(id)]) continue;
                used[static_cast<std::size_t>(id)] = true;
                edge_stack.push_back(id);
                if (tin[sv] != -1) {
                    low[su] = std::min(low[su], tin[sv]);
                    continue;
                }
                parent_edge[sv] = id;
                tin[sv] = low[sv] = timer++;
                path.push_back(v);
                continue;
            }
            path.pop_back();
            if (path.empty()) continue;
            const auto sp = static_cast<std::size_t>(path.back());
            low[sp] = std::min(low[sp], low[su]);
            if (low[su] >= tin[sp]) {
                std::vector<int> block;
                while (true) {
                    const int id = edge_stack.back();
                    edge_stack.pop_back();
                    block.push_back(id);
                    if (id == parent_edge[su]) break;
                }
                std::sort(block.begin(), block.end());
                blocks.push_back(std::move(block));
            }
        }
    }
    return blocks;
}

}
