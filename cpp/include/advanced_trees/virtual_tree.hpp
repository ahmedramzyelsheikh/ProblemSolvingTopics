#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "advanced_trees/lca.hpp"
#include "trees/euler_tour.hpp"

namespace ps::advanced_trees {

struct VirtualTree {
    std::vector<int> vertices;
    std::vector<int> parent;
};

class VirtualTreeBuilder {
public:
    VirtualTreeBuilder(const Adjacency& adjacency, int root) : tour_(trees::euler_tour(adjacency, root)), lifting_(adjacency, root) {}

    VirtualTree build(std::vector<int> keys) const {
        VirtualTree result;
        if (keys.empty()) return result;
        const auto by_entry = [this](int a, int b) { return tour_.tin[a] < tour_.tin[b]; };
        std::sort(keys.begin(), keys.end(), by_entry);
        keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
        const std::size_t k = keys.size();
        for (std::size_t i = 0; i + 1 < k; ++i) keys.push_back(lifting_.lca(keys[i], keys[i + 1]));
        std::sort(keys.begin(), keys.end(), by_entry);
        keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
        result.vertices = keys;
        result.parent.assign(keys.size(), -1);
        std::vector<int> stack;
        for (std::size_t i = 0; i < keys.size(); ++i) {
            while (!stack.empty() && !trees::is_ancestor(tour_, keys[stack.back()], keys[i])) stack.pop_back();
            if (!stack.empty()) result.parent[i] = stack.back();
            stack.push_back(static_cast<int>(i));
        }
        return result;
    }

    long long steiner_edges(const std::vector<int>& keys) const {
        const auto tree = build(keys);
        long long edges = 0;
        for (std::size_t i = 0; i < tree.vertices.size(); ++i) {
            if (tree.parent[i] >= 0) edges += lifting_.depth(tree.vertices[i]) - lifting_.depth(tree.vertices[tree.parent[i]]);
        }
        return edges;
    }

    int depth(int v) const { return lifting_.depth(v); }

private:
    trees::EulerTour tour_;
    BinaryLifting lifting_;
};

}
