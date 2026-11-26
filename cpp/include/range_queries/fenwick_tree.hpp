#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class FenwickTree {
public:
    explicit FenwickTree(int n) : tree_(static_cast<std::size_t>(n) + 1, 0) {}

    explicit FenwickTree(const std::vector<long long>& values) : tree_(values.size() + 1, 0) {
        for (std::size_t i = 1; i < tree_.size(); ++i) {
            tree_[i] += values[i - 1];
            const std::size_t parent = i + (i & (~i + 1));
            if (parent < tree_.size()) tree_[parent] += tree_[i];
        }
    }

    int size() const { return static_cast<int>(tree_.size()) - 1; }

    void add(int index, long long delta) {
        check(index);
        for (auto i = static_cast<std::size_t>(index) + 1; i < tree_.size(); i += i & (~i + 1)) tree_[i] += delta;
    }

    long long prefix_sum(int count) const {
        if (count < 0 || count > size()) throw std::out_of_range("prefix length out of range");
        long long sum = 0;
        for (auto i = static_cast<std::size_t>(count); i > 0; i -= i & (~i + 1)) sum += tree_[i];
        return sum;
    }

    long long range_sum(int left, int right) const { return prefix_sum(right) - prefix_sum(left); }

    int lower_bound(long long target) const {
        if (target <= 0) return 0;
        std::size_t position = 0;
        std::size_t step = 1;
        while (step * 2 < tree_.size()) step *= 2;
        for (; step > 0; step /= 2) {
            if (position + step < tree_.size() && tree_[position + step] < target) {
                position += step;
                target -= tree_[position];
            }
        }
        return static_cast<int>(position);
    }

private:
    void check(int index) const {
        if (index < 0 || index >= size()) throw std::out_of_range("index out of range");
    }

    std::vector<long long> tree_;
};

class RangeFenwickTree {
public:
    explicit RangeFenwickTree(int n) : base_(n), slope_(n), n_(n) {}

    void range_add(int left, int right, long long delta) {
        if (left < 0 || right > n_ || left > right) throw std::out_of_range("invalid range");
        point(left, delta);
        point(right, -delta);
    }

    long long prefix_sum(int count) const { return slope_.prefix_sum(count) * count + base_.prefix_sum(count); }

    long long range_sum(int left, int right) const { return prefix_sum(right) - prefix_sum(left); }

    long long point_value(int index) const { return range_sum(index, index + 1); }

private:
    void point(int index, long long delta) {
        if (index >= n_) return;
        slope_.add(index, delta);
        base_.add(index, -delta * index);
    }

    FenwickTree base_;
    FenwickTree slope_;
    int n_;
};

class FenwickTree2D {
public:
    FenwickTree2D(int rows, int cols)
        : rows_(rows), cols_(cols), tree_(static_cast<std::size_t>(rows) + 1, std::vector<long long>(static_cast<std::size_t>(cols) + 1, 0)) {}

    void add(int row, int col, long long delta) {
        if (row < 0 || row >= rows_ || col < 0 || col >= cols_) throw std::out_of_range("cell out of range");
        for (auto r = static_cast<std::size_t>(row) + 1; r < tree_.size(); r += r & (~r + 1))
            for (auto c = static_cast<std::size_t>(col) + 1; c < tree_[r].size(); c += c & (~c + 1)) tree_[r][c] += delta;
    }

    long long prefix_sum(int row_count, int col_count) const {
        long long sum = 0;
        for (auto r = static_cast<std::size_t>(row_count); r > 0; r -= r & (~r + 1))
            for (auto c = static_cast<std::size_t>(col_count); c > 0; c -= c & (~c + 1)) sum += tree_[r][c];
        return sum;
    }

    long long rectangle_sum(int row1, int col1, int row2, int col2) const {
        return prefix_sum(row2, col2) - prefix_sum(row1, col2) - prefix_sum(row2, col1) + prefix_sum(row1, col1);
    }

private:
    int rows_;
    int cols_;
    std::vector<std::vector<long long>> tree_;
};

}
