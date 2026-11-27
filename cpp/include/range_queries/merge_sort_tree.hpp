#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class MergeSortTree {
public:
    explicit MergeSortTree(const std::vector<long long>& values) : n_(static_cast<int>(values.size())), sorted_values_(values) {
        if (n_ == 0) throw std::invalid_argument("empty array");
        nodes_.resize(4 * values.size());
        build(1, 0, n_, values);
        std::sort(sorted_values_.begin(), sorted_values_.end());
        sorted_values_.erase(std::unique(sorted_values_.begin(), sorted_values_.end()), sorted_values_.end());
    }

    long long count_less(int left, int right, long long x) const {
        check(left, right);
        return count_less(1, 0, n_, left, right, x);
    }

    long long count_in(int left, int right, long long low, long long high) const {
        if (low >= high) return 0;
        return count_less(left, right, high) - count_less(left, right, low);
    }

    long long kth(int left, int right, int k) const {
        check(left, right);
        if (k < 0 || k >= right - left) throw std::out_of_range("rank out of range");
        std::size_t lo = 0;
        std::size_t hi = sorted_values_.size() - 1;
        while (lo < hi) {
            const std::size_t mid = (lo + hi) / 2;
            if (count_less(left, right, sorted_values_[mid] + 1) > k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return sorted_values_[lo];
    }

private:
    void check(int left, int right) const {
        if (left < 0 || right > n_ || left > right) throw std::out_of_range("invalid range");
    }

    void build(std::size_t v, int lo, int hi, const std::vector<long long>& values) {
        if (hi - lo == 1) {
            nodes_[v] = {values[static_cast<std::size_t>(lo)]};
            return;
        }
        const int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, values);
        build(2 * v + 1, mid, hi, values);
        nodes_[v].reserve(static_cast<std::size_t>(hi - lo));
        std::merge(nodes_[2 * v].begin(), nodes_[2 * v].end(), nodes_[2 * v + 1].begin(), nodes_[2 * v + 1].end(), std::back_inserter(nodes_[v]));
    }

    long long count_less(std::size_t v, int lo, int hi, int left, int right, long long x) const {
        if (right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return std::lower_bound(nodes_[v].begin(), nodes_[v].end(), x) - nodes_[v].begin();
        const int mid = (lo + hi) / 2;
        return count_less(2 * v, lo, mid, left, right, x) + count_less(2 * v + 1, mid, hi, left, right, x);
    }

    int n_;
    std::vector<long long> sorted_values_;
    std::vector<std::vector<long long>> nodes_;
};

}
