#pragma once

#include <cstddef>
#include <deque>
#include <stdexcept>
#include <utility>
#include <vector>

#include "graphs/graph.hpp"

namespace ps::graphs {

using WeightedGraph = std::vector<std::vector<std::pair<int, int>>>;

inline std::vector<int> zero_one_bfs(const WeightedGraph& graph, int source) {
    const std::size_t n = graph.size();
    check_vertex(static_cast<int>(n), source);
    std::vector<int> distance(n, -1);
    std::vector<bool> done(n, false);
    std::deque<int> pending;
    distance[static_cast<std::size_t>(source)] = 0;
    pending.push_back(source);
    while (!pending.empty()) {
        const int u = pending.front();
        pending.pop_front();
        const auto su = static_cast<std::size_t>(u);
        if (done[su]) continue;
        done[su] = true;
        for (const auto& [v, w] : graph[su]) {
            if (w != 0 && w != 1) throw std::invalid_argument("weights must be 0 or 1");
            const auto sv = static_cast<std::size_t>(v);
            const int candidate = distance[su] + w;
            if (distance[sv] != -1 && distance[sv] <= candidate) continue;
            distance[sv] = candidate;
            if (w == 0) {
                pending.push_front(v);
            } else {
                pending.push_back(v);
            }
        }
    }
    return distance;
}

}
