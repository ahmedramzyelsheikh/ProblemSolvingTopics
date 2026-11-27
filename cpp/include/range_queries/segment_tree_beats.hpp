#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class SegmentTreeBeats {
public:
    explicit SegmentTreeBeats(const std::vector<long long>& values) : n_(static_cast<int>(values.size())) {
        if (n_ == 0) throw std::invalid_argument("empty array");
        nodes_.resize(4 * values.size());
        build(1, 0, n_, values);
    }

    void chmin(int left, int right, long long x) {
        check(left, right);
        chmin(1, 0, n_, left, right, x);
    }

    void chmax(int left, int right, long long x) {
        check(left, right);
        chmax(1, 0, n_, left, right, x);
    }

    void add(int left, int right, long long x) {
        check(left, right);
        add(1, 0, n_, left, right, x);
    }

    long long sum(int left, int right) {
        check(left, right);
        return sum(1, 0, n_, left, right);
    }

    long long max(int left, int right) {
        check(left, right);
        if (left == right) throw std::out_of_range("empty range");
        return max(1, 0, n_, left, right);
    }

    long long min(int left, int right) {
        check(left, right);
        if (left == right) throw std::out_of_range("empty range");
        return min(1, 0, n_, left, right);
    }

private:
    static constexpr long long kNone = std::numeric_limits<long long>::max();

    struct Node {
        long long sum = 0;
        long long max1 = 0;
        long long max2 = -kNone;
        long long max_count = 0;
        long long min1 = 0;
        long long min2 = kNone;
        long long min_count = 0;
        long long lazy = 0;
        long long length = 0;
    };

    void check(int left, int right) const {
        if (left < 0 || right > n_ || left > right) throw std::out_of_range("invalid range");
    }

    void pull(std::size_t v) {
        Node& node = nodes_[v];
        const Node& a = nodes_[2 * v];
        const Node& b = nodes_[2 * v + 1];
        node.sum = a.sum + b.sum;
        if (a.max1 == b.max1) {
            node.max1 = a.max1;
            node.max2 = std::max(a.max2, b.max2);
            node.max_count = a.max_count + b.max_count;
        } else if (a.max1 > b.max1) {
            node.max1 = a.max1;
            node.max2 = std::max(a.max2, b.max1);
            node.max_count = a.max_count;
        } else {
            node.max1 = b.max1;
            node.max2 = std::max(a.max1, b.max2);
            node.max_count = b.max_count;
        }
        if (a.min1 == b.min1) {
            node.min1 = a.min1;
            node.min2 = std::min(a.min2, b.min2);
            node.min_count = a.min_count + b.min_count;
        } else if (a.min1 < b.min1) {
            node.min1 = a.min1;
            node.min2 = std::min(a.min2, b.min1);
            node.min_count = a.min_count;
        } else {
            node.min1 = b.min1;
            node.min2 = std::min(a.min1, b.min2);
            node.min_count = b.min_count;
        }
    }

    void build(std::size_t v, int lo, int hi, const std::vector<long long>& values) {
        Node& node = nodes_[v];
        node.length = hi - lo;
        if (hi - lo == 1) {
            const long long x = values[static_cast<std::size_t>(lo)];
            node.sum = node.max1 = node.min1 = x;
            node.max_count = node.min_count = 1;
            return;
        }
        const int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, values);
        build(2 * v + 1, mid, hi, values);
        pull(v);
    }

    void apply_chmin(std::size_t v, long long x) {
        Node& node = nodes_[v];
        if (node.max1 <= x) return;
        node.sum += (x - node.max1) * node.max_count;
        if (node.max1 == node.min1) {
            node.max1 = node.min1 = x;
        } else if (node.max1 == node.min2) {
            node.max1 = node.min2 = x;
        } else {
            node.max1 = x;
        }
    }

    void apply_chmax(std::size_t v, long long x) {
        Node& node = nodes_[v];
        if (node.min1 >= x) return;
        node.sum += (x - node.min1) * node.min_count;
        if (node.min1 == node.max1) {
            node.min1 = node.max1 = x;
        } else if (node.min1 == node.max2) {
            node.min1 = node.max2 = x;
        } else {
            node.min1 = x;
        }
    }

    void apply_add(std::size_t v, long long x) {
        Node& node = nodes_[v];
        node.sum += x * node.length;
        node.max1 += x;
        if (node.max2 != -kNone) node.max2 += x;
        node.min1 += x;
        if (node.min2 != kNone) node.min2 += x;
        node.lazy += x;
    }

    void push(std::size_t v) {
        Node& node = nodes_[v];
        if (node.lazy != 0) {
            apply_add(2 * v, node.lazy);
            apply_add(2 * v + 1, node.lazy);
            node.lazy = 0;
        }
        apply_chmin(2 * v, node.max1);
        apply_chmin(2 * v + 1, node.max1);
        apply_chmax(2 * v, node.min1);
        apply_chmax(2 * v + 1, node.min1);
    }

    void chmin(std::size_t v, int lo, int hi, int left, int right, long long x) {
        if (right <= lo || hi <= left || nodes_[v].max1 <= x) return;
        if (left <= lo && hi <= right && nodes_[v].max2 < x) {
            apply_chmin(v, x);
            return;
        }
        push(v);
        const int mid = (lo + hi) / 2;
        chmin(2 * v, lo, mid, left, right, x);
        chmin(2 * v + 1, mid, hi, left, right, x);
        pull(v);
    }

    void chmax(std::size_t v, int lo, int hi, int left, int right, long long x) {
        if (right <= lo || hi <= left || nodes_[v].min1 >= x) return;
        if (left <= lo && hi <= right && nodes_[v].min2 > x) {
            apply_chmax(v, x);
            return;
        }
        push(v);
        const int mid = (lo + hi) / 2;
        chmax(2 * v, lo, mid, left, right, x);
        chmax(2 * v + 1, mid, hi, left, right, x);
        pull(v);
    }

    void add(std::size_t v, int lo, int hi, int left, int right, long long x) {
        if (right <= lo || hi <= left) return;
        if (left <= lo && hi <= right) {
            apply_add(v, x);
            return;
        }
        push(v);
        const int mid = (lo + hi) / 2;
        add(2 * v, lo, mid, left, right, x);
        add(2 * v + 1, mid, hi, left, right, x);
        pull(v);
    }

    long long sum(std::size_t v, int lo, int hi, int left, int right) {
        if (right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return nodes_[v].sum;
        push(v);
        const int mid = (lo + hi) / 2;
        return sum(2 * v, lo, mid, left, right) + sum(2 * v + 1, mid, hi, left, right);
    }

    long long max(std::size_t v, int lo, int hi, int left, int right) {
        if (right <= lo || hi <= left) return -kNone;
        if (left <= lo && hi <= right) return nodes_[v].max1;
        push(v);
        const int mid = (lo + hi) / 2;
        return std::max(max(2 * v, lo, mid, left, right), max(2 * v + 1, mid, hi, left, right));
    }

    long long min(std::size_t v, int lo, int hi, int left, int right) {
        if (right <= lo || hi <= left) return kNone;
        if (left <= lo && hi <= right) return nodes_[v].min1;
        push(v);
        const int mid = (lo + hi) / 2;
        return std::min(min(2 * v, lo, mid, left, right), min(2 * v + 1, mid, hi, left, right));
    }

    int n_;
    std::vector<Node> nodes_;
};

}
