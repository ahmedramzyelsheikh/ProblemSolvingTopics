#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <vector>

namespace ps::dp {

struct WeightedArc {
    int from;
    int to;
    long long weight;
};

inline std::vector<int> dag_order(int n, const std::vector<WeightedArc>& arcs) {
    std::vector<int> indegree(static_cast<std::size_t>(n), 0);
    std::vector<std::vector<int>> out(static_cast<std::size_t>(n));
    for (const auto& arc : arcs) {
        if (arc.from < 0 || arc.from >= n || arc.to < 0 || arc.to >= n) throw std::out_of_range("vertex out of range");
        out[arc.from].push_back(arc.to);
        ++indegree[arc.to];
    }
    std::vector<int> order;
    for (int v = 0; v < n; ++v) {
        if (indegree[v] == 0) order.push_back(v);
    }
    for (std::size_t i = 0; i < order.size(); ++i) {
        for (int w : out[order[i]]) {
            if (--indegree[w] == 0) order.push_back(w);
        }
    }
    if (static_cast<int>(order.size()) != n) throw std::invalid_argument("the graph has a cycle");
    return order;
}

struct DagPaths {
    std::vector<long long> distance;
    std::vector<int> parent;
};

inline DagPaths best_paths(int n, const std::vector<WeightedArc>& arcs, int source, bool longest) {
    if (source < 0 || source >= n) throw std::out_of_range("source out of range");
    const auto order = dag_order(n, arcs);
    std::vector<std::vector<const WeightedArc*>> out(static_cast<std::size_t>(n));
    for (const auto& arc : arcs) out[arc.from].push_back(&arc);
    const long long none = longest ? LLONG_MIN : LLONG_MAX;
    DagPaths paths{std::vector<long long>(static_cast<std::size_t>(n), none), std::vector<int>(static_cast<std::size_t>(n), -1)};
    paths.distance[source] = 0;
    for (int v : order) {
        if (paths.distance[v] == none) continue;
        for (const WeightedArc* arc : out[v]) {
            const long long candidate = paths.distance[v] + arc->weight;
            long long& slot = paths.distance[arc->to];
            if (slot == none || (longest ? candidate > slot : candidate < slot)) {
                slot = candidate;
                paths.parent[arc->to] = v;
            }
        }
    }
    return paths;
}

inline DagPaths longest_paths(int n, const std::vector<WeightedArc>& arcs, int source) { return best_paths(n, arcs, source, true); }

inline DagPaths shortest_paths(int n, const std::vector<WeightedArc>& arcs, int source) { return best_paths(n, arcs, source, false); }

inline std::vector<int> path_to(const DagPaths& paths, int source, int target) {
    if (paths.distance[target] == LLONG_MIN || paths.distance[target] == LLONG_MAX) return {};
    std::vector<int> path;
    for (int v = target; v != -1; v = v == source ? -1 : paths.parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

inline std::vector<long long> count_paths(int n, const std::vector<WeightedArc>& arcs, int source, long long mod) {
    if (source < 0 || source >= n) throw std::out_of_range("source out of range");
    const auto order = dag_order(n, arcs);
    std::vector<std::vector<int>> out(static_cast<std::size_t>(n));
    for (const auto& arc : arcs) out[arc.from].push_back(arc.to);
    std::vector<long long> ways(static_cast<std::size_t>(n), 0);
    ways[source] = 1 % mod;
    for (int v : order) {
        for (int w : out[v]) ways[w] = (ways[w] + ways[v]) % mod;
    }
    return ways;
}

}
