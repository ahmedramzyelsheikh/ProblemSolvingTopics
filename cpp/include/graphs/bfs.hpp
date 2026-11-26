#pragma once

#include <algorithm>
#include <cstddef>
#include <queue>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs {

struct BfsResult {
    std::vector<int> distance;
    std::vector<int> parent;
    std::vector<int> origin;
};

inline BfsResult multi_source_bfs(const Graph& graph, const std::vector<int>& sources) {
    const std::size_t n = graph.size();
    BfsResult result{std::vector<int>(n, -1), std::vector<int>(n, -1), std::vector<int>(n, -1)};
    std::queue<int> pending;
    for (int s : sources) {
        check_vertex(static_cast<int>(n), s);
        if (result.distance[static_cast<std::size_t>(s)] == 0) continue;
        result.distance[static_cast<std::size_t>(s)] = 0;
        result.origin[static_cast<std::size_t>(s)] = s;
        pending.push(s);
    }
    while (!pending.empty()) {
        const int u = pending.front();
        pending.pop();
        for (int v : graph[static_cast<std::size_t>(u)]) {
            if (result.distance[static_cast<std::size_t>(v)] != -1) continue;
            result.distance[static_cast<std::size_t>(v)] = result.distance[static_cast<std::size_t>(u)] + 1;
            result.parent[static_cast<std::size_t>(v)] = u;
            result.origin[static_cast<std::size_t>(v)] = result.origin[static_cast<std::size_t>(u)];
            pending.push(v);
        }
    }
    return result;
}

inline BfsResult bfs(const Graph& graph, int source) { return multi_source_bfs(graph, {source}); }

inline std::vector<int> reconstruct_path(const BfsResult& result, int target) {
    if (result.distance[static_cast<std::size_t>(target)] == -1) return {};
    std::vector<int> path;
    for (int v = target; v != -1; v = result.parent[static_cast<std::size_t>(v)]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

}
