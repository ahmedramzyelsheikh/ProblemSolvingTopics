#pragma once

#include <stdexcept>

#include "range_queries/fenwick_tree.hpp"

namespace ps::range_queries {

class OrderedMultiset {
public:
    explicit OrderedMultiset(int universe) : counts_(universe), universe_(universe) {}

    void insert(int value, int copies = 1) {
        check(value);
        counts_.add(value, copies);
        size_ += copies;
    }

    bool erase(int value) {
        check(value);
        if (count(value) == 0) return false;
        counts_.add(value, -1);
        --size_;
        return true;
    }

    long long count(int value) const {
        check(value);
        return counts_.range_sum(value, value + 1);
    }

    long long count_less(int value) const {
        if (value <= 0) return 0;
        if (value >= universe_) return size_;
        return counts_.prefix_sum(value);
    }

    long long count_in(int low, int high) const { return low >= high ? 0 : count_less(high) - count_less(low); }

    int kth(long long k) const {
        if (k < 0 || k >= size_) throw std::out_of_range("rank out of range");
        return counts_.lower_bound(k + 1);
    }

    long long size() const { return size_; }

private:
    void check(int value) const {
        if (value < 0 || value >= universe_) throw std::out_of_range("value outside the universe");
    }

    FenwickTree counts_;
    int universe_;
    long long size_ = 0;
};

}
