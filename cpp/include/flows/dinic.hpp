#pragma once

#include <algorithm>
#include <climits>
#include <queue>
#include <tuple>
#include <vector>

#include "flows/edmonds_karp.hpp"
#include "flows/flow_network.hpp"

namespace ps::flows {

// Dinic: BFS builds the level graph, DFS with per-vertex edge pointers pushes a blocking flow.
// O(V² E) in general, O(E √V) on unit-capacity networks. Adds to the flow already in g.
class Dinic {
public:
    explicit Dinic(FlowNetwork& g) : g_(g), level_(static_cast<std::size_t>(g.size())), next_(static_cast<std::size_t>(g.size())) {}

    long long max_flow(int source, int sink, long long limit = LLONG_MAX) {
        long long total = 0;
        while (total < limit && build_levels(source, sink)) {
            std::fill(next_.begin(), next_.end(), 0);
            while (total < limit) {
                const long long pushed = push(source, sink, limit - total);
                if (pushed == 0) break;
                total += pushed;
            }
        }
        return total;
    }

    // Level of every vertex in the last BFS (−1 = unreachable): after max_flow, level ≥ 0 marks the source side of a
    // minimum cut.
    const std::vector<int>& levels() const { return level_; }

private:
    bool build_levels(int source, int sink) {
        std::fill(level_.begin(), level_.end(), -1);
        level_[source] = 0;
        std::queue<int> queue;
        queue.push(source);
        while (!queue.empty()) {
            const int v = queue.front();
            queue.pop();
            for (int id : g_.out(v)) {
                if (g_.residual(id) > 0 && level_[g_.to(id)] < 0) {
                    level_[g_.to(id)] = level_[v] + 1;
                    queue.push(g_.to(id));
                }
            }
        }
        return level_[sink] >= 0;
    }

    long long push(int v, int sink, long long amount) {
        if (v == sink) return amount;
        const auto& edges = g_.out(v);
        for (int& i = next_[v]; i < static_cast<int>(edges.size()); ++i) {
            const int id = edges[i];
            const int u = g_.to(id);
            if (level_[u] != level_[v] + 1 || g_.residual(id) <= 0) continue;
            const long long got = push(u, sink, std::min(amount, g_.residual(id)));
            if (got > 0) {
                g_.push(id, got);
                return got;
            }
        }
        return 0;
    }

    FlowNetwork& g_;
    std::vector<int> level_;
    std::vector<int> next_;
};

inline long long dinic(FlowNetwork& g, int source, int sink) { return Dinic(g).max_flow(source, sink); }

// Maximum set of edge-disjoint source → sink paths in a directed graph (each edge used at most once).
inline std::vector<std::vector<int>> edge_disjoint_paths(int n, const std::vector<std::pair<int, int>>& edges, int source, int sink) {
    FlowNetwork g(n);
    for (const auto& [u, v] : edges) g.add_edge(u, v, 1);
    dinic(g, source, sink);
    std::vector<std::vector<int>> paths;
    for (auto& [amount, path] : decompose_flow(g, source, sink)) {
        for (long long k = 0; k < amount; ++k) paths.push_back(path);
    }
    return paths;
}

}
