#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class DynamicSegmentTree {
public:
    DynamicSegmentTree(long long low, long long high) : low_(low), high_(high) {
        if (low >= high) throw std::invalid_argument("empty coordinate range");
        nodes_.push_back({0, -1, -1});
    }

    void add(long long position, long long delta) {
        if (position < low_ || position >= high_) throw std::out_of_range("position out of range");
        int node = 0;
        long long lo = low_;
        long long hi = high_;
        path_.clear();
        while (true) {
            path_.push_back(node);
            if (hi - lo == 1) break;
            const long long mid = lo + (hi - lo) / 2;
            const bool go_left = position < mid;
            int child = go_left ? nodes_[static_cast<std::size_t>(node)].left : nodes_[static_cast<std::size_t>(node)].right;
            if (child < 0) {
                nodes_.push_back({0, -1, -1});
                child = static_cast<int>(nodes_.size()) - 1;
                if (go_left) {
                    nodes_[static_cast<std::size_t>(node)].left = child;
                } else {
                    nodes_[static_cast<std::size_t>(node)].right = child;
                }
            }
            node = child;
            if (go_left) {
                hi = mid;
            } else {
                lo = mid;
            }
        }
        for (int v : path_) nodes_[static_cast<std::size_t>(v)].sum += delta;
    }

    long long query(long long left, long long right) const {
        if (left < low_ || right > high_ || left > right) throw std::out_of_range("invalid range");
        return query(0, low_, high_, left, right);
    }

    long long lower_bound(long long target) const {
        if (target <= 0) return low_;
        if (nodes_[0].sum < target) return high_;
        int node = 0;
        long long lo = low_;
        long long hi = high_;
        while (hi - lo > 1) {
            const long long mid = lo + (hi - lo) / 2;
            const int left = nodes_[static_cast<std::size_t>(node)].left;
            const long long left_sum = left < 0 ? 0 : nodes_[static_cast<std::size_t>(left)].sum;
            if (target <= left_sum) {
                node = left;
                hi = mid;
            } else {
                target -= left_sum;
                node = nodes_[static_cast<std::size_t>(node)].right;
                lo = mid;
            }
        }
        return lo;
    }

    std::size_t node_count() const { return nodes_.size(); }

private:
    struct Node {
        long long sum;
        int left;
        int right;
    };

    long long query(int node, long long lo, long long hi, long long left, long long right) const {
        if (node < 0 || right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return nodes_[static_cast<std::size_t>(node)].sum;
        const long long mid = lo + (hi - lo) / 2;
        return query(nodes_[static_cast<std::size_t>(node)].left, lo, mid, left, right) +
               query(nodes_[static_cast<std::size_t>(node)].right, mid, hi, left, right);
    }

    long long low_;
    long long high_;
    std::vector<Node> nodes_;
    std::vector<int> path_;
};

}
