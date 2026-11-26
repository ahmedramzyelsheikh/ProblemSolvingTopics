#pragma once

#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::graphs {

using Graph = std::vector<std::vector<int>>;
using EdgeList = std::vector<std::pair<int, int>>;

inline void check_vertex(int n, int v) {
    if (v < 0 || v >= n) throw std::out_of_range("vertex out of range");
}

inline Graph from_edges(int n, const EdgeList& edges, bool directed) {
    Graph graph(static_cast<std::size_t>(n));
    for (const auto& [u, v] : edges) {
        check_vertex(n, u);
        check_vertex(n, v);
        graph[static_cast<std::size_t>(u)].push_back(v);
        if (!directed) graph[static_cast<std::size_t>(v)].push_back(u);
    }
    return graph;
}

inline std::vector<std::vector<int>> adjacency_matrix(int n, const EdgeList& edges, bool directed) {
    std::vector<std::vector<int>> matrix(static_cast<std::size_t>(n), std::vector<int>(static_cast<std::size_t>(n), 0));
    for (const auto& [u, v] : edges) {
        check_vertex(n, u);
        check_vertex(n, v);
        ++matrix[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)];
        if (!directed && u != v) ++matrix[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)];
    }
    return matrix;
}

inline std::vector<int> in_degrees(const Graph& graph) {
    std::vector<int> degree(graph.size(), 0);
    for (const auto& neighbours : graph)
        for (int v : neighbours) ++degree[static_cast<std::size_t>(v)];
    return degree;
}

class CompressedGraph {
public:
    CompressedGraph(int n, const EdgeList& edges, bool directed) : start_(static_cast<std::size_t>(n) + 1, 0) {
        for (const auto& [u, v] : edges) {
            check_vertex(n, u);
            check_vertex(n, v);
            ++start_[static_cast<std::size_t>(u) + 1];
            if (!directed) ++start_[static_cast<std::size_t>(v) + 1];
        }
        for (std::size_t i = 1; i < start_.size(); ++i) start_[i] += start_[i - 1];
        target_.resize(static_cast<std::size_t>(start_.back()));
        std::vector<int> fill(start_.begin(), start_.end() - 1);
        for (const auto& [u, v] : edges) {
            target_[static_cast<std::size_t>(fill[static_cast<std::size_t>(u)]++)] = v;
            if (!directed) target_[static_cast<std::size_t>(fill[static_cast<std::size_t>(v)]++)] = u;
        }
    }

    int vertex_count() const { return static_cast<int>(start_.size()) - 1; }

    std::span<const int> neighbours(int v) const {
        const auto begin = static_cast<std::size_t>(start_[static_cast<std::size_t>(v)]);
        const auto end = static_cast<std::size_t>(start_[static_cast<std::size_t>(v) + 1]);
        return {target_.data() + begin, end - begin};
    }

private:
    std::vector<int> start_;
    std::vector<int> target_;
};

}
