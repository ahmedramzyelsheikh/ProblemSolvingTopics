#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::range_queries {

template <class T, class Op>
class SegmentTree {
public:
    SegmentTree(const std::vector<T>& values, T identity, Op op) : n_(values.size()), identity_(identity), op_(std::move(op)) {
        size_ = 1;
        while (size_ < n_) size_ <<= 1;
        tree_.assign(2 * size_, identity_);
        for (std::size_t i = 0; i < n_; ++i) tree_[size_ + i] = values[i];
        for (std::size_t i = size_; i-- > 1;) tree_[i] = op_(tree_[2 * i], tree_[2 * i + 1]);
    }

    SegmentTree(int n, T identity, Op op) : SegmentTree(std::vector<T>(static_cast<std::size_t>(n), identity), identity, std::move(op)) {}

    void set(int index, T value) {
        check(index);
        std::size_t i = size_ + static_cast<std::size_t>(index);
        tree_[i] = value;
        for (i /= 2; i >= 1; i /= 2) tree_[i] = op_(tree_[2 * i], tree_[2 * i + 1]);
    }

    T get(int index) const {
        check(index);
        return tree_[size_ + static_cast<std::size_t>(index)];
    }

    T query(int left, int right) const {
        if (left < 0 || right > static_cast<int>(n_) || left > right) throw std::out_of_range("invalid range");
        T result_left = identity_;
        T result_right = identity_;
        for (std::size_t l = size_ + static_cast<std::size_t>(left), r = size_ + static_cast<std::size_t>(right); l < r; l /= 2, r /= 2) {
            if (l & 1) result_left = op_(result_left, tree_[l++]);
            if (r & 1) result_right = op_(tree_[--r], result_right);
        }
        return op_(result_left, result_right);
    }

    template <class Predicate>
    int max_right(int left, Predicate good) const {
        if (left < 0 || left > static_cast<int>(n_)) throw std::out_of_range("invalid start");
        if (left == static_cast<int>(n_)) return left;
        std::size_t l = size_ + static_cast<std::size_t>(left);
        T accumulated = identity_;
        do {
            while (l % 2 == 0) l /= 2;
            if (!good(op_(accumulated, tree_[l]))) {
                while (l < size_) {
                    l *= 2;
                    if (good(op_(accumulated, tree_[l]))) {
                        accumulated = op_(accumulated, tree_[l]);
                        ++l;
                    }
                }
                return static_cast<int>(l - size_);
            }
            accumulated = op_(accumulated, tree_[l]);
            ++l;
        } while ((l & (~l + 1)) != l);
        return static_cast<int>(n_);
    }

private:
    void check(int index) const {
        if (index < 0 || index >= static_cast<int>(n_)) throw std::out_of_range("index out of range");
    }

    std::size_t n_;
    std::size_t size_ = 1;
    T identity_;
    Op op_;
    std::vector<T> tree_;
};

}
