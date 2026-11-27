#pragma once

#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::advanced_trees {

class LinkCutTree {
public:
    explicit LinkCutTree(const std::vector<long long>& values) : nodes_(values.size() + 1) {
        for (std::size_t i = 0; i < values.size(); ++i) {
            nodes_[i + 1].value = values[i];
            nodes_[i + 1].sum = values[i];
        }
    }

    int size() const { return static_cast<int>(nodes_.size()) - 1; }

    bool connected(int u, int v) {
        check(u);
        check(v);
        return find_root(u + 1) == find_root(v + 1);
    }

    bool link(int u, int v) {
        if (connected(u, v)) return false;
        make_root(u + 1);
        nodes_[u + 1].parent = v + 1;
        return true;
    }

    bool cut(int u, int v) {
        check(u);
        check(v);
        const int x = u + 1;
        const int y = v + 1;
        make_root(x);
        access(y);
        push(x);
        if (nodes_[y].child[0] != x || nodes_[x].child[1] != 0) return false;
        nodes_[y].child[0] = 0;
        nodes_[x].parent = 0;
        pull(y);
        return true;
    }

    void set(int v, long long value) {
        check(v);
        access(v + 1);
        nodes_[v + 1].value = value;
        pull(v + 1);
    }

    long long path_sum(int u, int v) {
        if (!connected(u, v)) throw std::invalid_argument("vertices are not connected");
        make_root(u + 1);
        access(v + 1);
        return nodes_[v + 1].sum;
    }

    int lca(int root, int u, int v) {
        if (!connected(root, u) || !connected(root, v)) throw std::invalid_argument("vertices are not connected");
        make_root(root + 1);
        access(u + 1);
        return access(v + 1) - 1;
    }

private:
    struct Node {
        int child[2] = {0, 0};
        int parent = 0;
        bool reversed = false;
        long long value = 0;
        long long sum = 0;
    };

    void check(int v) const {
        if (v < 0 || v >= size()) throw std::out_of_range("vertex out of range");
    }

    bool is_root(int x) const {
        const int p = nodes_[x].parent;
        return p == 0 || (nodes_[p].child[0] != x && nodes_[p].child[1] != x);
    }

    void pull(int x) { nodes_[x].sum = nodes_[x].value + nodes_[nodes_[x].child[0]].sum + nodes_[nodes_[x].child[1]].sum; }

    void push(int x) {
        if (!nodes_[x].reversed) return;
        std::swap(nodes_[x].child[0], nodes_[x].child[1]);
        for (int c : nodes_[x].child) {
            if (c != 0) nodes_[c].reversed ^= true;
        }
        nodes_[x].reversed = false;
    }

    void rotate(int x) {
        const int p = nodes_[x].parent;
        const int g = nodes_[p].parent;
        const int side = nodes_[p].child[1] == x ? 1 : 0;
        if (!is_root(p)) nodes_[g].child[nodes_[g].child[1] == p ? 1 : 0] = x;
        nodes_[x].parent = g;
        const int moved = nodes_[x].child[side ^ 1];
        nodes_[p].child[side] = moved;
        if (moved != 0) nodes_[moved].parent = p;
        nodes_[x].child[side ^ 1] = p;
        nodes_[p].parent = x;
        pull(p);
        pull(x);
    }

    void splay(int x) {
        path_.clear();
        for (int y = x;; y = nodes_[y].parent) {
            path_.push_back(y);
            if (is_root(y)) break;
        }
        for (auto it = path_.rbegin(); it != path_.rend(); ++it) push(*it);
        while (!is_root(x)) {
            const int p = nodes_[x].parent;
            if (!is_root(p)) {
                const int g = nodes_[p].parent;
                rotate((nodes_[g].child[1] == p) == (nodes_[p].child[1] == x) ? p : x);
            }
            rotate(x);
        }
    }

    int access(int x) {
        int last = 0;
        for (int y = x; y != 0; y = nodes_[y].parent) {
            splay(y);
            nodes_[y].child[1] = last;
            pull(y);
            last = y;
        }
        splay(x);
        return last;
    }

    void make_root(int x) {
        access(x);
        nodes_[x].reversed ^= true;
        push(x);
    }

    int find_root(int x) {
        access(x);
        push(x);
        while (nodes_[x].child[0] != 0) {
            x = nodes_[x].child[0];
            push(x);
        }
        splay(x);
        return x;
    }

    std::vector<Node> nodes_;
    std::vector<int> path_;
};

}
