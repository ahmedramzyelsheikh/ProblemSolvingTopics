#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::range_queries {

class MergeableSegmentTrees {
public:
    explicit MergeableSegmentTrees(int universe) : universe_(universe) {
        if (universe < 1) throw std::invalid_argument("universe must be positive");
        nodes_.push_back({0, 0, 0, 0, 0});
    }

    int make(int value, long long copies = 1) {
        if (value < 0 || value >= universe_) throw std::out_of_range("value outside the universe");
        return insert(0, 0, universe_, value, copies);
    }

    int insert(int root, int value, long long copies = 1) {
        if (value < 0 || value >= universe_) throw std::out_of_range("value outside the universe");
        return insert(root, 0, universe_, value, copies);
    }

    int merge(int a, int b) { return merge(a, b, 0, universe_); }

    long long count(int root, int low, int high) const { return count(root, 0, universe_, low, high); }

    long long total(int root) const { return nodes_[static_cast<std::size_t>(root)].count; }

    std::pair<int, long long> mode(int root) const {
        if (root == 0) throw std::out_of_range("empty set");
        return {nodes_[static_cast<std::size_t>(root)].best_value, nodes_[static_cast<std::size_t>(root)].best_count};
    }

    std::size_t node_count() const { return nodes_.size(); }

private:
    struct Node {
        long long count;
        long long best_count;
        int best_value;
        int left;
        int right;
    };

    void pull(int v) {
        auto& node = nodes_[static_cast<std::size_t>(v)];
        const auto& l = nodes_[static_cast<std::size_t>(node.left)];
        const auto& r = nodes_[static_cast<std::size_t>(node.right)];
        node.count = l.count + r.count;
        if (node.left != 0 && (node.right == 0 || l.best_count >= r.best_count)) {
            node.best_count = l.best_count;
            node.best_value = l.best_value;
        } else {
            node.best_count = r.best_count;
            node.best_value = r.best_value;
        }
    }

    int insert(int node, int lo, int hi, int value, long long copies) {
        if (node == 0) {
            nodes_.push_back({0, 0, lo, 0, 0});
            node = static_cast<int>(nodes_.size()) - 1;
        }
        if (hi - lo == 1) {
            auto& leaf = nodes_[static_cast<std::size_t>(node)];
            leaf.count += copies;
            leaf.best_count = leaf.count;
            leaf.best_value = lo;
            return node;
        }
        const int mid = (lo + hi) / 2;
        if (value < mid) {
            const int child = insert(nodes_[static_cast<std::size_t>(node)].left, lo, mid, value, copies);
            nodes_[static_cast<std::size_t>(node)].left = child;
        } else {
            const int child = insert(nodes_[static_cast<std::size_t>(node)].right, mid, hi, value, copies);
            nodes_[static_cast<std::size_t>(node)].right = child;
        }
        pull(node);
        return node;
    }

    int merge(int a, int b, int lo, int hi) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (hi - lo == 1) {
            auto& leaf = nodes_[static_cast<std::size_t>(a)];
            leaf.count += nodes_[static_cast<std::size_t>(b)].count;
            leaf.best_count = leaf.count;
            return a;
        }
        const int mid = (lo + hi) / 2;
        const int left = merge(nodes_[static_cast<std::size_t>(a)].left, nodes_[static_cast<std::size_t>(b)].left, lo, mid);
        const int right = merge(nodes_[static_cast<std::size_t>(a)].right, nodes_[static_cast<std::size_t>(b)].right, mid, hi);
        nodes_[static_cast<std::size_t>(a)].left = left;
        nodes_[static_cast<std::size_t>(a)].right = right;
        pull(a);
        return a;
    }

    long long count(int node, int lo, int hi, int low, int high) const {
        if (node == 0 || high <= lo || hi <= low) return 0;
        if (low <= lo && hi <= high) return nodes_[static_cast<std::size_t>(node)].count;
        const int mid = (lo + hi) / 2;
        return count(nodes_[static_cast<std::size_t>(node)].left, lo, mid, low, high) +
               count(nodes_[static_cast<std::size_t>(node)].right, mid, hi, low, high);
    }

    int universe_;
    std::vector<Node> nodes_;
};

inline std::vector<std::pair<int, long long>> subtree_modes(const trees::Adjacency& adjacency, const std::vector<int>& colours, int root) {
    const auto tree = trees::root_tree(adjacency, root);
    int universe = 1;
    for (int c : colours) universe = std::max(universe, c + 1);
    MergeableSegmentTrees forest(universe);
    const std::size_t n = adjacency.size();
    std::vector<int> handle(n, 0);
    std::vector<std::pair<int, long long>> answer(n);
    for (std::size_t i = n; i-- > 0;) {
        const auto v = static_cast<std::size_t>(tree.preorder[i]);
        handle[v] = forest.insert(handle[v], colours[v]);
        answer[v] = forest.mode(handle[v]);
        const int parent = tree.parent[v];
        if (parent >= 0) handle[static_cast<std::size_t>(parent)] = forest.merge(handle[static_cast<std::size_t>(parent)], handle[v]);
    }
    return answer;
}

}
