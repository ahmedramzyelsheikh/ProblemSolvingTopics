#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::linear_ds {

template <class T>
class DynamicArray {
public:
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    std::size_t total_moves() const { return moves_; }

    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }

    T& at(std::size_t index) {
        if (index >= size_) throw std::out_of_range("index out of range");
        return data_[index];
    }

    const T& at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("index out of range");
        return data_[index];
    }

    T& back() {
        if (size_ == 0) throw std::out_of_range("empty array");
        return data_[size_ - 1];
    }

    void reserve(std::size_t wanted) {
        if (wanted <= capacity_) return;
        std::unique_ptr<T[]> bigger(new T[wanted]);
        for (std::size_t i = 0; i < size_; ++i) bigger[i] = std::move(data_[i]);
        moves_ += size_;
        data_ = std::move(bigger);
        capacity_ = wanted;
    }

    void push_back(T value) {
        if (size_ == capacity_) reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        data_[size_++] = std::move(value);
    }

    void pop_back() {
        if (size_ == 0) throw std::out_of_range("empty array");
        --size_;
    }

    void insert(std::size_t index, T value) {
        if (index > size_) throw std::out_of_range("index out of range");
        if (size_ == capacity_) reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        for (std::size_t i = size_; i > index; --i) data_[i] = std::move(data_[i - 1]);
        data_[index] = std::move(value);
        ++size_;
    }

    void erase(std::size_t index) {
        if (index >= size_) throw std::out_of_range("index out of range");
        for (std::size_t i = index; i + 1 < size_; ++i) data_[i] = std::move(data_[i + 1]);
        --size_;
    }

    void clear() { size_ = 0; }

private:
    std::unique_ptr<T[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    std::size_t moves_ = 0;
};

inline void rotate_left(std::vector<long long>& a, std::size_t k) {
    if (a.empty()) return;
    k %= a.size();
    std::reverse(a.begin(), a.begin() + static_cast<std::ptrdiff_t>(k));
    std::reverse(a.begin() + static_cast<std::ptrdiff_t>(k), a.end());
    std::reverse(a.begin(), a.end());
}

inline std::vector<long long> spiral_order(const std::vector<std::vector<long long>>& matrix) {
    std::vector<long long> result;
    if (matrix.empty() || matrix[0].empty()) return result;
    long long top = 0;
    long long bottom = static_cast<long long>(matrix.size()) - 1;
    long long left = 0;
    long long right = static_cast<long long>(matrix[0].size()) - 1;
    const auto at = [&](long long r, long long c) {
        return matrix[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
    };
    while (top <= bottom && left <= right) {
        for (long long c = left; c <= right; ++c) result.push_back(at(top, c));
        for (long long r = top + 1; r <= bottom; ++r) result.push_back(at(r, right));
        if (top < bottom) {
            for (long long c = right - 1; c >= left; --c) result.push_back(at(bottom, c));
        }
        if (left < right) {
            for (long long r = bottom - 1; r > top; --r) result.push_back(at(r, left));
        }
        ++top;
        --bottom;
        ++left;
        --right;
    }
    return result;
}

}
