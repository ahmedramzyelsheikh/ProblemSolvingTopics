#pragma once

#include <bit>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::range_queries {

template <class T, class Op>
class SparseTable {
public:
    SparseTable(const std::vector<T>& values, Op op) : op_(std::move(op)) {
        const std::size_t n = values.size();
        table_.push_back(values);
        for (std::size_t length = 2; length <= n; length <<= 1) {
            const auto& previous = table_.back();
            std::vector<T> level;
            level.reserve(n - length + 1);
            for (std::size_t i = 0; i + length <= n; ++i) level.push_back(op_(previous[i], previous[i + length / 2]));
            table_.push_back(std::move(level));
        }
    }

    T query(int left, int right) const {
        if (left < 0 || right > static_cast<int>(table_[0].size()) || left >= right) throw std::out_of_range("empty or invalid range");
        const auto length = static_cast<unsigned>(right - left);
        const auto k = static_cast<std::size_t>(std::bit_width(length) - 1);
        return op_(table_[k][static_cast<std::size_t>(left)], table_[k][static_cast<std::size_t>(right) - (std::size_t{1} << k)]);
    }

private:
    Op op_;
    std::vector<std::vector<T>> table_;
};

template <class T, class Op>
class DisjointSparseTable {
public:
    DisjointSparseTable(const std::vector<T>& values, Op op) : op_(std::move(op)), size_(values.size()) {
        std::size_t padded = 1;
        while (padded < size_) padded <<= 1;
        levels_ = static_cast<std::size_t>(std::bit_width(padded)) - 1;
        data_ = values;
        data_.resize(padded, values.empty() ? T{} : values.back());
        table_.assign(levels_, std::vector<T>(padded));
        for (std::size_t level = 0; level < levels_; ++level) {
            const std::size_t half = std::size_t{1} << level;
            for (std::size_t mid = half; mid < padded; mid += 2 * half) {
                table_[level][mid - 1] = data_[mid - 1];
                for (std::size_t i = mid - 1; i-- > mid - half;) table_[level][i] = op_(data_[i], table_[level][i + 1]);
                table_[level][mid] = data_[mid];
                for (std::size_t i = mid + 1; i < mid + half; ++i) table_[level][i] = op_(table_[level][i - 1], data_[i]);
            }
        }
    }

    T query(int left, int right) const {
        if (left < 0 || right > static_cast<int>(size_) || left >= right) throw std::out_of_range("empty or invalid range");
        const auto l = static_cast<std::size_t>(left);
        const auto r = static_cast<std::size_t>(right) - 1;
        if (l == r) return data_[l];
        const auto level = static_cast<std::size_t>(std::bit_width(l ^ r)) - 1;
        return op_(table_[level][l], table_[level][r]);
    }

private:
    Op op_;
    std::size_t size_;
    std::size_t levels_ = 0;
    std::vector<T> data_;
    std::vector<std::vector<T>> table_;
};

}
