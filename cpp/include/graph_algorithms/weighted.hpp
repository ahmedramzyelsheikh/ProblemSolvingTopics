#pragma once

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::graph_algorithms {

inline constexpr long long kUnreachable = std::numeric_limits<long long>::max();
inline constexpr long long kNegativeInfinity = std::numeric_limits<long long>::min();

struct WeightedEdge {
    int from;
    int to;
    long long weight;
};

using WeightedGraph = std::vector<std::vector<std::pair<int, long long>>>;

inline WeightedGraph weighted_graph(int n, const std::vector<WeightedEdge>& edges, bool directed) {
    WeightedGraph graph(static_cast<std::size_t>(n));
    for (const auto& e : edges) {
        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n) throw std::out_of_range("vertex out of range");
        graph[static_cast<std::size_t>(e.from)].push_back({e.to, e.weight});
        if (!directed) graph[static_cast<std::size_t>(e.to)].push_back({e.from, e.weight});
    }
    return graph;
}

}
