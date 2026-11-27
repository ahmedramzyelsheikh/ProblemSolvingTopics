#pragma once

#include <optional>
#include <stdexcept>
#include <vector>

namespace ps::advanced_trees {

class SplayTree {
public:
    SplayTree() { nodes_.push_back(Node{}); }

    int size() const { return nodes_[root_].size; }

    bool contains(long long key) {
        const int x = find(key);
        return x != 0 && nodes_[x].key == key;
    }

    bool insert(long long key) {
        if (root_ == 0) {
            root_ = create(key, 0);
            return true;
        }
        int x = root_;
        while (true) {
            if (key == nodes_[x].key) {
                splay(x);
                return false;
            }
            int& next = key < nodes_[x].key ? nodes_[x].left : nodes_[x].right;
            if (next == 0) {
                const int fresh = create(key, x);
                (key < nodes_[x].key ? nodes_[x].left : nodes_[x].right) = fresh;
                splay(fresh);
                return true;
            }
            x = next;
        }
    }

    bool erase(long long key) {
        const int x = find(key);
        if (x == 0 || nodes_[x].key != key) return false;
        const int left = nodes_[x].left;
        const int right = nodes_[x].right;
        if (left != 0) nodes_[left].parent = 0;
        if (right != 0) nodes_[right].parent = 0;
        if (left == 0) {
            root_ = right;
            return true;
        }
        int m = left;
        while (nodes_[m].right != 0) m = nodes_[m].right;
        root_ = left;
        splay(m);
        nodes_[m].right = right;
        if (right != 0) nodes_[right].parent = m;
        pull(m);
        return true;
    }

    long long count_less(long long key) {
        long long result = 0;
        int x = root_;
        int last = 0;
        while (x != 0) {
            last = x;
            if (nodes_[x].key < key) {
                result += nodes_[nodes_[x].left].size + 1;
                x = nodes_[x].right;
            } else {
                x = nodes_[x].left;
            }
        }
        if (last != 0) splay(last);
        return result;
    }

    long long kth(int k) {
        if (k < 0 || k >= size()) throw std::out_of_range("rank out of range");
        int x = root_;
        while (true) {
            const int left_size = nodes_[nodes_[x].left].size;
            if (k < left_size) {
                x = nodes_[x].left;
            } else if (k == left_size) {
                splay(x);
                return nodes_[x].key;
            } else {
                k -= left_size + 1;
                x = nodes_[x].right;
            }
        }
    }

    std::optional<long long> lower_bound(long long key) {
        int x = root_;
        int last = 0;
        int best = 0;
        while (x != 0) {
            last = x;
            if (nodes_[x].key >= key) {
                best = x;
                x = nodes_[x].left;
            } else {
                x = nodes_[x].right;
            }
        }
        if (last != 0) splay(last);
        if (best == 0) return std::nullopt;
        return nodes_[best].key;
    }

private:
    struct Node {
        long long key = 0;
        int left = 0;
        int right = 0;
        int parent = 0;
        int size = 0;
    };

    int create(long long key, int parent) {
        nodes_.push_back(Node{key, 0, 0, parent, 1});
        return static_cast<int>(nodes_.size()) - 1;
    }

    int find(long long key) {
        int x = root_;
        int last = 0;
        while (x != 0) {
            last = x;
            if (key == nodes_[x].key) break;
            x = key < nodes_[x].key ? nodes_[x].left : nodes_[x].right;
        }
        if (last != 0) splay(last);
        return last;
    }

    void pull(int x) { nodes_[x].size = 1 + nodes_[nodes_[x].left].size + nodes_[nodes_[x].right].size; }

    void rotate(int x) {
        const int p = nodes_[x].parent;
        const int g = nodes_[p].parent;
        if (nodes_[p].left == x) {
            nodes_[p].left = nodes_[x].right;
            if (nodes_[x].right != 0) nodes_[nodes_[x].right].parent = p;
            nodes_[x].right = p;
        } else {
            nodes_[p].right = nodes_[x].left;
            if (nodes_[x].left != 0) nodes_[nodes_[x].left].parent = p;
            nodes_[x].left = p;
        }
        nodes_[p].parent = x;
        nodes_[x].parent = g;
        if (g != 0) (nodes_[g].left == p ? nodes_[g].left : nodes_[g].right) = x;
        pull(p);
        pull(x);
    }

    void splay(int x) {
        while (nodes_[x].parent != 0) {
            const int p = nodes_[x].parent;
            const int g = nodes_[p].parent;
            if (g != 0) rotate((nodes_[g].left == p) == (nodes_[p].left == x) ? p : x);
            rotate(x);
        }
        root_ = x;
    }

    std::vector<Node> nodes_;
    int root_ = 0;
};

}
