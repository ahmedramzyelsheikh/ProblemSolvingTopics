#pragma once

#include <algorithm>
#include <cstddef>
#include <queue>
#include <stack>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::trees {

using Adjacency = std::vector<std::vector<int>>;

inline Adjacency adjacency_from_edges(int n, const std::vector<std::pair<int, int>>& edges) {
    Adjacency adjacency(static_cast<std::size_t>(n));
    for (const auto& [u, v] : edges) {
        adjacency[static_cast<std::size_t>(u)].push_back(v);
        adjacency[static_cast<std::size_t>(v)].push_back(u);
    }
    return adjacency;
}

struct RootedTree {
    std::vector<int> parent;
    std::vector<int> depth;
    std::vector<int> subtree_size;
    std::vector<int> preorder;
};

inline RootedTree root_tree(const Adjacency& adjacency, int root) {
    const std::size_t n = adjacency.size();
    RootedTree tree{std::vector<int>(n, -1), std::vector<int>(n, 0), std::vector<int>(n, 1), {}};
    tree.preorder.reserve(n);
    std::stack<int> pending;
    pending.push(root);
    while (!pending.empty()) {
        const int u = pending.top();
        pending.pop();
        tree.preorder.push_back(u);
        if (tree.preorder.size() > n) throw std::invalid_argument("the graph has a cycle");
        const auto& neighbours = adjacency[static_cast<std::size_t>(u)];
        for (auto it = neighbours.rbegin(); it != neighbours.rend(); ++it) {
            const int v = *it;
            if (v == tree.parent[static_cast<std::size_t>(u)]) continue;
            tree.parent[static_cast<std::size_t>(v)] = u;
            tree.depth[static_cast<std::size_t>(v)] = tree.depth[static_cast<std::size_t>(u)] + 1;
            pending.push(v);
        }
    }
    if (tree.preorder.size() != n) throw std::invalid_argument("the graph is not connected");
    for (std::size_t i = n; i-- > 1;) {
        const int u = tree.preorder[i];
        tree.subtree_size[static_cast<std::size_t>(tree.parent[static_cast<std::size_t>(u)])] += tree.subtree_size[static_cast<std::size_t>(u)];
    }
    return tree;
}

inline std::vector<std::vector<int>> level_order(const Adjacency& adjacency, int root) {
    std::vector<std::vector<int>> levels;
    std::vector<int> parent(adjacency.size(), -1);
    std::queue<std::pair<int, int>> pending;
    pending.push({root, 0});
    while (!pending.empty()) {
        const auto [u, level] = pending.front();
        pending.pop();
        if (static_cast<std::size_t>(level) == levels.size()) levels.emplace_back();
        levels[static_cast<std::size_t>(level)].push_back(u);
        for (int v : adjacency[static_cast<std::size_t>(u)]) {
            if (v == parent[static_cast<std::size_t>(u)]) continue;
            parent[static_cast<std::size_t>(v)] = u;
            pending.push({v, level + 1});
        }
    }
    return levels;
}

struct BinaryTree {
    std::vector<int> left;
    std::vector<int> right;
    int root = -1;
};

inline std::vector<int> preorder(const BinaryTree& tree) {
    std::vector<int> order;
    std::stack<int> pending;
    if (tree.root >= 0) pending.push(tree.root);
    while (!pending.empty()) {
        const int u = pending.top();
        pending.pop();
        order.push_back(u);
        if (tree.right[static_cast<std::size_t>(u)] >= 0) pending.push(tree.right[static_cast<std::size_t>(u)]);
        if (tree.left[static_cast<std::size_t>(u)] >= 0) pending.push(tree.left[static_cast<std::size_t>(u)]);
    }
    return order;
}

inline std::vector<int> inorder(const BinaryTree& tree) {
    std::vector<int> order;
    std::stack<int> pending;
    int u = tree.root;
    while (u >= 0 || !pending.empty()) {
        while (u >= 0) {
            pending.push(u);
            u = tree.left[static_cast<std::size_t>(u)];
        }
        u = pending.top();
        pending.pop();
        order.push_back(u);
        u = tree.right[static_cast<std::size_t>(u)];
    }
    return order;
}

inline std::vector<int> postorder(const BinaryTree& tree) {
    std::vector<int> order;
    std::stack<int> pending;
    if (tree.root >= 0) pending.push(tree.root);
    while (!pending.empty()) {
        const int u = pending.top();
        pending.pop();
        order.push_back(u);
        if (tree.left[static_cast<std::size_t>(u)] >= 0) pending.push(tree.left[static_cast<std::size_t>(u)]);
        if (tree.right[static_cast<std::size_t>(u)] >= 0) pending.push(tree.right[static_cast<std::size_t>(u)]);
    }
    std::reverse(order.begin(), order.end());
    return order;
}

inline BinaryTree build_from_preorder_inorder(const std::vector<int>& pre, const std::vector<int>& in) {
    const std::size_t n = pre.size();
    if (in.size() != n) throw std::invalid_argument("traversals have different lengths");
    BinaryTree tree{std::vector<int>(n, -1), std::vector<int>(n, -1), n == 0 ? -1 : pre[0]};
    std::stack<int> path;
    if (n > 0) path.push(pre[0]);
    std::size_t j = 0;
    for (std::size_t i = 1; i < n; ++i) {
        const int node = pre[i];
        int top = path.top();
        if (top != in[j]) {
            tree.left[static_cast<std::size_t>(top)] = node;
        } else {
            while (!path.empty() && path.top() == in[j]) {
                top = path.top();
                path.pop();
                ++j;
            }
            tree.right[static_cast<std::size_t>(top)] = node;
        }
        path.push(node);
    }
    return tree;
}

}
