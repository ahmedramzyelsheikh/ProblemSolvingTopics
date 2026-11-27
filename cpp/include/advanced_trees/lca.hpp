#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "range_queries/sparse_table.hpp"
#include "trees/euler_tour.hpp"
#include "trees/tree_traversal.hpp"

namespace ps::advanced_trees {

using trees::Adjacency;

class BinaryLifting {
public:
    BinaryLifting(const Adjacency& adjacency, int root) {
        const auto tree = trees::root_tree(adjacency, root);
        const int n = static_cast<int>(adjacency.size());
        depth_ = tree.depth;
        int levels = 1;
        while ((1 << levels) < n) ++levels;
        up_.assign(static_cast<std::size_t>(levels), std::vector<int>(static_cast<std::size_t>(n)));
        for (int v = 0; v < n; ++v) up_[0][v] = tree.parent[v] < 0 ? v : tree.parent[v];
        for (std::size_t k = 1; k < up_.size(); ++k) {
            for (int v = 0; v < n; ++v) up_[k][v] = up_[k - 1][up_[k - 1][v]];
        }
    }

    int depth(int v) const { return depth_[v]; }

    int kth_ancestor(int v, int k) const {
        if (k < 0 || k > depth_[v]) return -1;
        for (std::size_t j = 0; k > 0; ++j, k >>= 1) {
            if (k & 1) v = up_[j][v];
        }
        return v;
    }

    int lca(int u, int v) const {
        if (depth_[u] < depth_[v]) std::swap(u, v);
        u = kth_ancestor(u, depth_[u] - depth_[v]);
        if (u == v) return u;
        for (std::size_t j = up_.size(); j-- > 0;) {
            if (up_[j][u] != up_[j][v]) {
                u = up_[j][u];
                v = up_[j][v];
            }
        }
        return up_[0][u];
    }

    int distance(int u, int v) const { return depth_[u] + depth_[v] - 2 * depth_[lca(u, v)]; }

    int kth_on_path(int u, int v, int k) const {
        const int w = lca(u, v);
        const int up_part = depth_[u] - depth_[w];
        const int total = up_part + depth_[v] - depth_[w];
        if (k < 0 || k > total) return -1;
        if (k <= up_part) return kth_ancestor(u, k);
        return kth_ancestor(v, total - k);
    }

private:
    std::vector<int> depth_;
    std::vector<std::vector<int>> up_;
};

class EulerLca {
public:
    EulerLca(const Adjacency& adjacency, int root)
        : depth_(trees::root_tree(adjacency, root).depth), first_(adjacency.size(), -1), table_(build(adjacency, root), MinByDepth{}) {}

    int lca(int u, int v) const {
        int l = first_[u];
        int r = first_[v];
        if (l > r) std::swap(l, r);
        return table_.query(l, r + 1).second;
    }

private:
    struct MinByDepth {
        std::pair<int, int> operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) const { return a < b ? a : b; }
    };

    std::vector<std::pair<int, int>> build(const Adjacency& adjacency, int root) {
        const auto walk = trees::euler_walk(adjacency, root);
        std::vector<std::pair<int, int>> items;
        items.reserve(walk.size());
        for (std::size_t i = 0; i < walk.size(); ++i) {
            const int v = walk[i];
            if (first_[v] < 0) first_[v] = static_cast<int>(i);
            items.push_back({depth_[v], v});
        }
        return items;
    }

    std::vector<int> depth_;
    std::vector<int> first_;
    range_queries::SparseTable<std::pair<int, int>, MinByDepth> table_;
};

class SuccessorLifting {
public:
    SuccessorLifting(const std::vector<int>& next, long long max_steps) {
        if (max_steps < 0) throw std::invalid_argument("negative step bound");
        const std::size_t levels = std::max<std::size_t>(1, static_cast<std::size_t>(std::bit_width(static_cast<unsigned long long>(max_steps))));
        jump_.assign(levels, next);
        for (std::size_t k = 1; k < levels; ++k) {
            for (std::size_t v = 0; v < next.size(); ++v) jump_[k][v] = jump_[k - 1][jump_[k - 1][v]];
        }
        max_steps_ = max_steps;
    }

    int jump(int v, long long steps) const {
        if (steps < 0 || steps > max_steps_) throw std::out_of_range("steps outside the prepared range");
        for (std::size_t j = 0; steps > 0; ++j, steps >>= 1) {
            if (steps & 1) v = jump_[j][v];
        }
        return v;
    }

private:
    std::vector<std::vector<int>> jump_;
    long long max_steps_ = 0;
};

}
