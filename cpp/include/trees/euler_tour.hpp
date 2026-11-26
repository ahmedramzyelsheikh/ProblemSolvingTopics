#pragma once

#include <cstddef>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::trees {

struct EulerTour {
    std::vector<int> tin;
    std::vector<int> tout;
    std::vector<int> order;
};

inline EulerTour euler_tour(const Adjacency& adjacency, int root) {
    const auto tree = root_tree(adjacency, root);
    const std::size_t n = adjacency.size();
    EulerTour tour{std::vector<int>(n), std::vector<int>(n), tree.preorder};
    for (std::size_t i = 0; i < n; ++i) tour.tin[static_cast<std::size_t>(tree.preorder[i])] = static_cast<int>(i);
    for (std::size_t v = 0; v < n; ++v) tour.tout[v] = tour.tin[v] + tree.subtree_size[v] - 1;
    return tour;
}

inline bool is_ancestor(const EulerTour& tour, int ancestor, int v) {
    return tour.tin[static_cast<std::size_t>(ancestor)] <= tour.tin[static_cast<std::size_t>(v)] &&
           tour.tout[static_cast<std::size_t>(v)] <= tour.tout[static_cast<std::size_t>(ancestor)];
}

inline std::vector<long long> subtree_sums(const EulerTour& tour, const std::vector<long long>& value) {
    const std::size_t n = tour.order.size();
    std::vector<long long> prefix(n + 1, 0);
    for (std::size_t i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + value[static_cast<std::size_t>(tour.order[i])];
    std::vector<long long> sums(n);
    for (std::size_t v = 0; v < n; ++v) {
        sums[v] = prefix[static_cast<std::size_t>(tour.tout[v]) + 1] - prefix[static_cast<std::size_t>(tour.tin[v])];
    }
    return sums;
}

inline std::vector<int> euler_walk(const Adjacency& adjacency, int root) {
    const std::size_t n = adjacency.size();
    std::vector<int> walk;
    walk.reserve(2 * n - 1);
    std::vector<int> parent(n, -1);
    std::vector<std::size_t> next_child(n, 0);
    std::vector<int> path{root};
    walk.push_back(root);
    while (!path.empty()) {
        const int u = path.back();
        auto& index = next_child[static_cast<std::size_t>(u)];
        const auto& neighbours = adjacency[static_cast<std::size_t>(u)];
        while (index < neighbours.size() && neighbours[index] == parent[static_cast<std::size_t>(u)]) ++index;
        if (index == neighbours.size()) {
            path.pop_back();
            if (!path.empty()) walk.push_back(path.back());
            continue;
        }
        const int v = neighbours[index++];
        parent[static_cast<std::size_t>(v)] = u;
        path.push_back(v);
        walk.push_back(v);
    }
    return walk;
}

}
