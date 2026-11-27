#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class PersistentSegmentTree {
public:
    explicit PersistentSegmentTree(int n) : n_(n) {
        if (n < 1) throw std::invalid_argument("need at least one position");
        nodes_.push_back({0, 0, 0});
    }

    int size() const { return n_; }
    std::size_t node_count() const { return nodes_.size(); }

    int empty_version() const { return 0; }

    int build(const std::vector<long long>& values) {
        if (static_cast<int>(values.size()) != n_) throw std::invalid_argument("size mismatch");
        return build(0, n_, values);
    }

    int add(int root, int index, long long delta) {
        check(index);
        return update(root, 0, n_, index, delta, false);
    }

    int set(int root, int index, long long value) {
        check(index);
        return update(root, 0, n_, index, value, true);
    }

    long long query(int root, int left, int right) const {
        if (left < 0 || right > n_ || left > right) throw std::out_of_range("invalid range");
        return query(root, 0, n_, left, right);
    }

    int kth_difference(int older, int newer, long long k) const {
        int lo = 0;
        int hi = n_;
        while (hi - lo > 1) {
            const int mid = (lo + hi) / 2;
            const long long left_count = nodes_[static_cast<std::size_t>(nodes_[static_cast<std::size_t>(newer)].left)].sum -
                                         nodes_[static_cast<std::size_t>(nodes_[static_cast<std::size_t>(older)].left)].sum;
            if (k < left_count) {
                older = nodes_[static_cast<std::size_t>(older)].left;
                newer = nodes_[static_cast<std::size_t>(newer)].left;
                hi = mid;
            } else {
                k -= left_count;
                older = nodes_[static_cast<std::size_t>(older)].right;
                newer = nodes_[static_cast<std::size_t>(newer)].right;
                lo = mid;
            }
        }
        return lo;
    }

private:
    struct Node {
        long long sum;
        int left;
        int right;
    };

    void check(int index) const {
        if (index < 0 || index >= n_) throw std::out_of_range("index out of range");
    }

    int create(long long sum, int left, int right) {
        nodes_.push_back({sum, left, right});
        return static_cast<int>(nodes_.size()) - 1;
    }

    int build(int lo, int hi, const std::vector<long long>& values) {
        if (hi - lo == 1) return create(values[static_cast<std::size_t>(lo)], 0, 0);
        const int mid = (lo + hi) / 2;
        const int left = build(lo, mid, values);
        const int right = build(mid, hi, values);
        return create(nodes_[static_cast<std::size_t>(left)].sum + nodes_[static_cast<std::size_t>(right)].sum, left, right);
    }

    int update(int node, int lo, int hi, int index, long long value, bool assign) {
        if (hi - lo == 1) return create(assign ? value : nodes_[static_cast<std::size_t>(node)].sum + value, 0, 0);
        const int mid = (lo + hi) / 2;
        int left = nodes_[static_cast<std::size_t>(node)].left;
        int right = nodes_[static_cast<std::size_t>(node)].right;
        if (index < mid) {
            left = update(left, lo, mid, index, value, assign);
        } else {
            right = update(right, mid, hi, index, value, assign);
        }
        return create(nodes_[static_cast<std::size_t>(left)].sum + nodes_[static_cast<std::size_t>(right)].sum, left, right);
    }

    long long query(int node, int lo, int hi, int left, int right) const {
        if (node == 0 || right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return nodes_[static_cast<std::size_t>(node)].sum;
        const int mid = (lo + hi) / 2;
        return query(nodes_[static_cast<std::size_t>(node)].left, lo, mid, left, right) +
               query(nodes_[static_cast<std::size_t>(node)].right, mid, hi, left, right);
    }

    int n_;
    std::vector<Node> nodes_;
};

class RangeKthSmallest {
public:
    explicit RangeKthSmallest(const std::vector<long long>& values) : sorted_(values), tree_(std::max<int>(1, static_cast<int>(values.size()))) {
        std::sort(sorted_.begin(), sorted_.end());
        sorted_.erase(std::unique(sorted_.begin(), sorted_.end()), sorted_.end());
        roots_.push_back(tree_.empty_version());
        for (long long v : values) {
            const int id = static_cast<int>(std::lower_bound(sorted_.begin(), sorted_.end(), v) - sorted_.begin());
            roots_.push_back(tree_.add(roots_.back(), id, 1));
        }
    }

    long long kth(int left, int right, int k) const {
        check(left, right);
        if (k < 0 || k >= right - left) throw std::out_of_range("rank out of range");
        return sorted_[static_cast<std::size_t>(tree_.kth_difference(roots_[static_cast<std::size_t>(left)], roots_[static_cast<std::size_t>(right)], k))];
    }

    long long count_less(int left, int right, long long x) const {
        check(left, right);
        const int id = static_cast<int>(std::lower_bound(sorted_.begin(), sorted_.end(), x) - sorted_.begin());
        if (id == 0) return 0;
        return tree_.query(roots_[static_cast<std::size_t>(right)], 0, id) - tree_.query(roots_[static_cast<std::size_t>(left)], 0, id);
    }

private:
    void check(int left, int right) const {
        if (left < 0 || right >= static_cast<int>(roots_.size()) || left > right) throw std::out_of_range("invalid range");
    }

    std::vector<long long> sorted_;
    PersistentSegmentTree tree_;
    std::vector<int> roots_;
};

}
