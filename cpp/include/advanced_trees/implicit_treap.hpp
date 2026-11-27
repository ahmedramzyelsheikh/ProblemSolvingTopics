#pragma once

#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::advanced_trees {

class ImplicitTreap {
public:
    explicit ImplicitTreap(std::uint64_t seed = 5489) : rng_(seed) { nodes_.push_back(Node{}); }

    int size() const { return nodes_[root_].size; }

    void insert(int position, long long value) {
        if (position < 0 || position > size()) throw std::out_of_range("position out of range");
        nodes_.push_back(Node{0, 0, static_cast<std::uint32_t>(rng_()), 1, value, value, 0, false});
        const int fresh = static_cast<int>(nodes_.size()) - 1;
        auto [a, b] = split(root_, position);
        root_ = merge(merge(a, fresh), b);
    }

    void erase(int position) {
        check(position, position + 1);
        auto [a, rest] = split(root_, position);
        auto [middle, b] = split(rest, 1);
        static_cast<void>(middle);
        root_ = merge(a, b);
    }

    long long get(int position) { return sum(position, position + 1); }

    void reverse(int left, int right) {
        check(left, right);
        apply(left, right, [this](int t) { nodes_[t].reversed ^= true; });
    }

    void add(int left, int right, long long delta) {
        check(left, right);
        apply(left, right, [this, delta](int t) { add_to(t, delta); });
    }

    long long sum(int left, int right) {
        check(left, right);
        long long result = 0;
        apply(left, right, [this, &result](int t) { result = nodes_[t].sum; });
        return result;
    }

    std::vector<long long> to_vector() {
        std::vector<long long> out;
        out.reserve(static_cast<std::size_t>(size()));
        std::vector<int> stack;
        int t = root_;
        while (t != 0 || !stack.empty()) {
            while (t != 0) {
                push(t);
                stack.push_back(t);
                t = nodes_[t].left;
            }
            t = stack.back();
            stack.pop_back();
            out.push_back(nodes_[t].value);
            t = nodes_[t].right;
        }
        return out;
    }

private:
    struct Node {
        int left = 0;
        int right = 0;
        std::uint32_t priority = 0;
        int size = 0;
        long long value = 0;
        long long sum = 0;
        long long lazy = 0;
        bool reversed = false;
    };

    void check(int left, int right) const {
        if (left < 0 || right > size() || left >= right) throw std::out_of_range("empty or invalid range");
    }

    template <class F>
    void apply(int left, int right, F f) {
        auto [a, rest] = split(root_, left);
        auto [middle, b] = split(rest, right - left);
        f(middle);
        root_ = merge(merge(a, middle), b);
    }

    void add_to(int t, long long delta) {
        if (t == 0) return;
        nodes_[t].value += delta;
        nodes_[t].sum += delta * nodes_[t].size;
        nodes_[t].lazy += delta;
    }

    void push(int t) {
        Node& node = nodes_[t];
        if (node.reversed) {
            std::swap(node.left, node.right);
            if (node.left) nodes_[node.left].reversed ^= true;
            if (node.right) nodes_[node.right].reversed ^= true;
            node.reversed = false;
        }
        if (node.lazy != 0) {
            add_to(node.left, node.lazy);
            add_to(node.right, node.lazy);
            nodes_[t].lazy = 0;
        }
    }

    void pull(int t) {
        Node& node = nodes_[t];
        node.size = 1 + nodes_[node.left].size + nodes_[node.right].size;
        node.sum = node.value + nodes_[node.left].sum + nodes_[node.right].sum;
    }

    std::pair<int, int> split(int t, int count) {
        if (t == 0) return {0, 0};
        push(t);
        if (nodes_[nodes_[t].left].size >= count) {
            auto [a, b] = split(nodes_[t].left, count);
            nodes_[t].left = b;
            pull(t);
            return {a, t};
        }
        auto [a, b] = split(nodes_[t].right, count - nodes_[nodes_[t].left].size - 1);
        nodes_[t].right = a;
        pull(t);
        return {t, b};
    }

    int merge(int a, int b) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (nodes_[a].priority > nodes_[b].priority) {
            push(a);
            nodes_[a].right = merge(nodes_[a].right, b);
            pull(a);
            return a;
        }
        push(b);
        nodes_[b].left = merge(a, nodes_[b].left);
        pull(b);
        return b;
    }

    std::mt19937 rng_;
    std::vector<Node> nodes_;
    int root_ = 0;
};

}
