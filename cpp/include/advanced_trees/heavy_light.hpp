#pragma once

#include <algorithm>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::advanced_trees {

using trees::Adjacency;

class HeavyLight {
public:
    HeavyLight(const Adjacency& adjacency, int root) {
        const auto tree = trees::root_tree(adjacency, root);
        const std::size_t n = adjacency.size();
        parent_ = tree.parent;
        depth_ = tree.depth;
        size_ = tree.subtree_size;
        heavy_.assign(n, -1);
        for (std::size_t v = 0; v < n; ++v) {
            for (int c : adjacency[v]) {
                if (c == parent_[v]) continue;
                if (heavy_[v] < 0 || size_[c] > size_[heavy_[v]]) heavy_[v] = c;
            }
        }
        head_.assign(n, 0);
        position_.assign(n, 0);
        order_.assign(n, 0);
        int next = 0;
        std::vector<int> heads{root};
        while (!heads.empty()) {
            const int h = heads.back();
            heads.pop_back();
            for (int v = h; v >= 0; v = heavy_[v]) {
                head_[v] = h;
                position_[v] = next;
                order_[next++] = v;
                for (int c : adjacency[v]) {
                    if (c != parent_[v] && c != heavy_[v]) heads.push_back(c);
                }
            }
        }
    }

    int position(int v) const { return position_[v]; }
    int vertex_at(int position) const { return order_[position]; }
    int head(int v) const { return head_[v]; }
    int parent(int v) const { return parent_[v]; }
    int depth(int v) const { return depth_[v]; }
    std::pair<int, int> subtree_range(int v) const { return {position_[v], position_[v] + size_[v]}; }

    int lca(int u, int v) const {
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
            u = parent_[head_[u]];
        }
        return depth_[u] < depth_[v] ? u : v;
    }

    std::vector<std::pair<int, int>> path_segments(int u, int v, bool edges_only = false) const {
        std::vector<std::pair<int, int>> segments;
        while (head_[u] != head_[v]) {
            if (depth_[head_[u]] < depth_[head_[v]]) std::swap(u, v);
            segments.push_back({position_[head_[u]], position_[u] + 1});
            u = parent_[head_[u]];
        }
        if (depth_[u] > depth_[v]) std::swap(u, v);
        const int from = position_[u] + (edges_only ? 1 : 0);
        if (from <= position_[v]) segments.push_back({from, position_[v] + 1});
        return segments;
    }

private:
    std::vector<int> parent_;
    std::vector<int> depth_;
    std::vector<int> size_;
    std::vector<int> heavy_;
    std::vector<int> head_;
    std::vector<int> position_;
    std::vector<int> order_;
};

class PathQueries {
public:
    PathQueries(const Adjacency& adjacency, const std::vector<long long>& values, int root)
        : hld_(adjacency, root), n_(static_cast<int>(adjacency.size())), sum_(2 * adjacency.size(), 0), max_(2 * adjacency.size(), LLONG_MIN) {
        if (values.size() != adjacency.size()) throw std::invalid_argument("one value per vertex");
        for (int v = 0; v < n_; ++v) {
            sum_[n_ + hld_.position(v)] = values[v];
            max_[n_ + hld_.position(v)] = values[v];
        }
        for (int i = n_ - 1; i >= 1; --i) pull(i);
    }

    void set(int v, long long value) {
        int i = n_ + hld_.position(v);
        sum_[i] = value;
        max_[i] = value;
        for (i /= 2; i >= 1; i /= 2) pull(i);
    }

    long long path_sum(int u, int v) const {
        long long total = 0;
        for (const auto& [l, r] : hld_.path_segments(u, v)) total += range(l, r).first;
        return total;
    }

    long long path_max(int u, int v) const {
        long long best = LLONG_MIN;
        for (const auto& [l, r] : hld_.path_segments(u, v)) best = std::max(best, range(l, r).second);
        return best;
    }

    long long subtree_sum(int v) const {
        const auto [l, r] = hld_.subtree_range(v);
        return range(l, r).first;
    }

    const HeavyLight& decomposition() const { return hld_; }

private:
    void pull(int i) {
        sum_[i] = sum_[2 * i] + sum_[2 * i + 1];
        max_[i] = std::max(max_[2 * i], max_[2 * i + 1]);
    }

    std::pair<long long, long long> range(int l, int r) const {
        long long s = 0;
        long long m = LLONG_MIN;
        for (l += n_, r += n_; l < r; l /= 2, r /= 2) {
            if (l & 1) {
                s += sum_[l];
                m = std::max(m, max_[l++]);
            }
            if (r & 1) {
                s += sum_[--r];
                m = std::max(m, max_[r]);
            }
        }
        return {s, m};
    }

    HeavyLight hld_;
    int n_;
    std::vector<long long> sum_;
    std::vector<long long> max_;
};

}
