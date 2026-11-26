#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <stack>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::trees {

class BinarySearchTree {
public:
    bool insert(long long key) {
        int parent = -1;
        int u = root_;
        while (u >= 0) {
            if (key == nodes_[static_cast<std::size_t>(u)].key) return false;
            parent = u;
            u = key < nodes_[static_cast<std::size_t>(u)].key ? nodes_[static_cast<std::size_t>(u)].left : nodes_[static_cast<std::size_t>(u)].right;
        }
        const int created = allocate(key);
        if (parent < 0) {
            root_ = created;
        } else if (key < nodes_[static_cast<std::size_t>(parent)].key) {
            nodes_[static_cast<std::size_t>(parent)].left = created;
        } else {
            nodes_[static_cast<std::size_t>(parent)].right = created;
        }
        ++size_;
        return true;
    }

    bool contains(long long key) const {
        int u = root_;
        while (u >= 0) {
            const Node& node = nodes_[static_cast<std::size_t>(u)];
            if (key == node.key) return true;
            u = key < node.key ? node.left : node.right;
        }
        return false;
    }

    bool erase(long long key) {
        int parent = -1;
        int u = root_;
        while (u >= 0 && nodes_[static_cast<std::size_t>(u)].key != key) {
            parent = u;
            u = key < nodes_[static_cast<std::size_t>(u)].key ? nodes_[static_cast<std::size_t>(u)].left : nodes_[static_cast<std::size_t>(u)].right;
        }
        if (u < 0) return false;
        Node& target = nodes_[static_cast<std::size_t>(u)];
        if (target.left >= 0 && target.right >= 0) {
            int successor_parent = u;
            int successor = target.right;
            while (nodes_[static_cast<std::size_t>(successor)].left >= 0) {
                successor_parent = successor;
                successor = nodes_[static_cast<std::size_t>(successor)].left;
            }
            target.key = nodes_[static_cast<std::size_t>(successor)].key;
            parent = successor_parent;
            u = successor;
        }
        const Node& removed = nodes_[static_cast<std::size_t>(u)];
        const int child = removed.left >= 0 ? removed.left : removed.right;
        if (parent < 0) {
            root_ = child;
        } else if (nodes_[static_cast<std::size_t>(parent)].left == u) {
            nodes_[static_cast<std::size_t>(parent)].left = child;
        } else {
            nodes_[static_cast<std::size_t>(parent)].right = child;
        }
        free_.push_back(u);
        --size_;
        return true;
    }

    std::optional<long long> lower_bound(long long key) const {
        std::optional<long long> best;
        int u = root_;
        while (u >= 0) {
            const Node& node = nodes_[static_cast<std::size_t>(u)];
            if (node.key >= key) {
                best = node.key;
                u = node.left;
            } else {
                u = node.right;
            }
        }
        return best;
    }

    std::vector<long long> sorted_keys() const {
        std::vector<long long> keys;
        std::stack<int> pending;
        int u = root_;
        while (u >= 0 || !pending.empty()) {
            while (u >= 0) {
                pending.push(u);
                u = nodes_[static_cast<std::size_t>(u)].left;
            }
            u = pending.top();
            pending.pop();
            keys.push_back(nodes_[static_cast<std::size_t>(u)].key);
            u = nodes_[static_cast<std::size_t>(u)].right;
        }
        return keys;
    }

    int height() const {
        int best = 0;
        std::stack<std::pair<int, int>> pending;
        if (root_ >= 0) pending.push({root_, 1});
        while (!pending.empty()) {
            const auto [u, depth] = pending.top();
            pending.pop();
            best = std::max(best, depth);
            const Node& node = nodes_[static_cast<std::size_t>(u)];
            if (node.left >= 0) pending.push({node.left, depth + 1});
            if (node.right >= 0) pending.push({node.right, depth + 1});
        }
        return best;
    }

    std::size_t size() const { return size_; }

private:
    struct Node {
        long long key;
        int left;
        int right;
    };

    int allocate(long long key) {
        if (!free_.empty()) {
            const int index = free_.back();
            free_.pop_back();
            nodes_[static_cast<std::size_t>(index)] = {key, -1, -1};
            return index;
        }
        nodes_.push_back({key, -1, -1});
        return static_cast<int>(nodes_.size()) - 1;
    }

    std::vector<Node> nodes_;
    std::vector<int> free_;
    int root_ = -1;
    std::size_t size_ = 0;
};

inline bool is_valid_bst(const BinaryTree& tree, const std::vector<long long>& value) {
    const auto order = inorder(tree);
    for (std::size_t i = 1; i < order.size(); ++i) {
        if (value[static_cast<std::size_t>(order[i - 1])] >= value[static_cast<std::size_t>(order[i])]) return false;
    }
    return true;
}

}
