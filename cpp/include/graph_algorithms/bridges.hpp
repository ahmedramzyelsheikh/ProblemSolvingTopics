#pragma once

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graph_algorithms {

using graphs::EdgeList;

struct IncidenceList {
    std::vector<std::vector<std::pair<int, int>>> incident;
};

inline IncidenceList incidence(int n, const EdgeList& edges) {
    IncidenceList result{std::vector<std::vector<std::pair<int, int>>>(static_cast<std::size_t>(n))};
    for (std::size_t id = 0; id < edges.size(); ++id) {
        const auto [u, v] = edges[id];
        graphs::check_vertex(n, u);
        graphs::check_vertex(n, v);
        result.incident[static_cast<std::size_t>(u)].push_back({v, static_cast<int>(id)});
        if (u != v) result.incident[static_cast<std::size_t>(v)].push_back({u, static_cast<int>(id)});
    }
    return result;
}

struct BridgesAndCuts {
    std::vector<int> bridges;
    std::vector<int> articulation_points;
};

inline BridgesAndCuts bridges_and_articulation_points(int n, const EdgeList& edges) {
    const auto graph = incidence(n, edges);
    const auto size = static_cast<std::size_t>(n);
    std::vector<int> tin(size, -1);
    std::vector<int> low(size, 0);
    std::vector<int> parent_edge(size, -1);
    std::vector<std::size_t> next(size, 0);
    std::vector<int> children(size, 0);
    std::vector<bool> cut(size, false);
    BridgesAndCuts result;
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
                if (id == parent_edge[su]) continue;
                if (tin[sv] != -1) {
                    low[su] = std::min(low[su], tin[sv]);
                    continue;
                }
                parent_edge[sv] = id;
                tin[sv] = low[sv] = timer++;
                ++children[su];
                path.push_back(v);
                continue;
            }
            path.pop_back();
            if (path.empty()) {
                if (children[su] >= 2) cut[su] = true;
                continue;
            }
            const int p = path.back();
            const auto sp = static_cast<std::size_t>(p);
            low[sp] = std::min(low[sp], low[su]);
            if (low[su] > tin[sp]) result.bridges.push_back(parent_edge[su]);
            if (low[su] >= tin[sp] && p != root) cut[sp] = true;
        }
    }
    std::sort(result.bridges.begin(), result.bridges.end());
    for (int v = 0; v < n; ++v)
        if (cut[static_cast<std::size_t>(v)]) result.articulation_points.push_back(v);
    return result;
}

}
