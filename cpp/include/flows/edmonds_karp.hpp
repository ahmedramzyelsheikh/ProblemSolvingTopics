#pragma once

#include <algorithm>
#include <climits>
#include <queue>
#include <utility>
#include <vector>

#include "flows/flow_network.hpp"

namespace ps::flows {

// Edmonds–Karp: augment along a shortest (fewest edges) residual path found by BFS, O(V · E²).
// Adds to the flow already in g and returns the amount added.
inline long long edmonds_karp(FlowNetwork& g, int source, int sink) {
    long long total = 0;
    std::vector<int> parent_edge(static_cast<std::size_t>(g.size()));
    while (true) {
        std::fill(parent_edge.begin(), parent_edge.end(), -1);
        std::queue<int> queue;
        queue.push(source);
        std::vector<char> seen(static_cast<std::size_t>(g.size()), 0);
        seen[source] = 1;
        while (!queue.empty() && !seen[sink]) {
            const int v = queue.front();
            queue.pop();
            for (int id : g.out(v)) {
                const int u = g.to(id);
                if (!seen[u] && g.residual(id) > 0) {
                    seen[u] = 1;
                    parent_edge[u] = id;
                    queue.push(u);
                }
            }
        }
        if (!seen[sink]) break;
        long long bottleneck = LLONG_MAX;
        for (int v = sink; v != source; v = g.from(parent_edge[v])) bottleneck = std::min(bottleneck, g.residual(parent_edge[v]));
        for (int v = sink; v != source; v = g.from(parent_edge[v])) g.push(parent_edge[v], bottleneck);
        total += bottleneck;
    }
    return total;
}

// Splits the flow leaving source into source → sink paths with amounts (flow cycles are ignored).
// Works on a copy of the flow; g is not changed.
inline std::vector<std::pair<long long, std::vector<int>>> decompose_flow(const FlowNetwork& g, int source, int sink) {
    std::vector<long long> remaining(static_cast<std::size_t>(g.edge_count()), 0);
    for (int id = 0; id < g.edge_count(); id += 2) remaining[id] = std::max(0LL, g.flow(id));
    std::vector<std::pair<long long, std::vector<int>>> paths;
    while (true) {
        std::vector<int> parent_edge(static_cast<std::size_t>(g.size()), -1);
        std::vector<char> seen(static_cast<std::size_t>(g.size()), 0);
        std::vector<int> stack{source};
        seen[source] = 1;
        while (!stack.empty() && !seen[sink]) {
            const int v = stack.back();
            stack.pop_back();
            for (int id : g.out(v)) {
                if (id % 2 == 0 && remaining[id] > 0 && !seen[g.to(id)]) {
                    seen[g.to(id)] = 1;
                    parent_edge[g.to(id)] = id;
                    stack.push_back(g.to(id));
                }
            }
        }
        if (!seen[sink] || source == sink) break;
        long long amount = LLONG_MAX;
        std::vector<int> path{sink};
        for (int v = sink; v != source; v = g.from(parent_edge[v])) {
            amount = std::min(amount, remaining[parent_edge[v]]);
            path.push_back(g.from(parent_edge[v]));
        }
        for (int v = sink; v != source; v = g.from(parent_edge[v])) remaining[parent_edge[v]] -= amount;
        std::reverse(path.begin(), path.end());
        paths.emplace_back(amount, path);
    }
    return paths;
}

}
