#pragma once

#include <cstddef>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace ps::core_techniques {

class PrefixSum {
public:
    explicit PrefixSum(const std::vector<long long>& a) : prefix_(a.size() + 1, 0) {
        for (std::size_t i = 0; i < a.size(); ++i) prefix_[i + 1] = prefix_[i] + a[i];
    }

    long long sum(std::size_t left, std::size_t right) const {
        if (left > right || right >= size()) throw std::out_of_range("invalid range");
        return prefix_[right + 1] - prefix_[left];
    }

    std::size_t size() const { return prefix_.size() - 1; }

private:
    std::vector<long long> prefix_;
};

class PrefixSum2D {
public:
    explicit PrefixSum2D(const std::vector<std::vector<long long>>& grid)
        : rows_(grid.size()), cols_(grid.empty() ? 0 : grid[0].size()), prefix_((rows_ + 1) * (cols_ + 1), 0) {
        for (std::size_t r = 0; r < rows_; ++r) {
            for (std::size_t c = 0; c < cols_; ++c) {
                at(r + 1, c + 1) = grid[r][c] + at(r, c + 1) + at(r + 1, c) - at(r, c);
            }
        }
    }

    long long sum(std::size_t r1, std::size_t c1, std::size_t r2, std::size_t c2) const {
        if (r1 > r2 || c1 > c2 || r2 >= rows_ || c2 >= cols_) throw std::out_of_range("invalid rectangle");
        return at(r2 + 1, c2 + 1) - at(r1, c2 + 1) - at(r2 + 1, c1) + at(r1, c1);
    }

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<long long> prefix_;

    long long& at(std::size_t r, std::size_t c) { return prefix_[r * (cols_ + 1) + c]; }
    long long at(std::size_t r, std::size_t c) const { return prefix_[r * (cols_ + 1) + c]; }
};

struct RangeAdd {
    std::size_t left;
    std::size_t right;
    long long delta;
};

inline std::vector<long long> apply_range_adds(std::size_t n, const std::vector<RangeAdd>& updates) {
    std::vector<long long> difference(n + 1, 0);
    for (const auto& u : updates) {
        if (u.left > u.right || u.right >= n) throw std::out_of_range("invalid range");
        difference[u.left] += u.delta;
        difference[u.right + 1] -= u.delta;
    }
    std::vector<long long> result(n);
    long long running = 0;
    for (std::size_t i = 0; i < n; ++i) {
        running += difference[i];
        result[i] = running;
    }
    return result;
}

struct RectAdd {
    std::size_t r1;
    std::size_t c1;
    std::size_t r2;
    std::size_t c2;
    long long delta;
};

inline std::vector<std::vector<long long>> apply_rect_adds(std::size_t rows, std::size_t cols,
                                                           const std::vector<RectAdd>& updates) {
    std::vector<std::vector<long long>> difference(rows + 1, std::vector<long long>(cols + 1, 0));
    for (const auto& u : updates) {
        if (u.r1 > u.r2 || u.c1 > u.c2 || u.r2 >= rows || u.c2 >= cols) throw std::out_of_range("invalid rectangle");
        difference[u.r1][u.c1] += u.delta;
        difference[u.r1][u.c2 + 1] -= u.delta;
        difference[u.r2 + 1][u.c1] -= u.delta;
        difference[u.r2 + 1][u.c2 + 1] += u.delta;
    }
    std::vector<std::vector<long long>> result(rows, std::vector<long long>(cols, 0));
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < cols; ++c) {
            long long value = difference[r][c];
            if (r > 0) value += result[r - 1][c];
            if (c > 0) value += result[r][c - 1];
            if (r > 0 && c > 0) value -= result[r - 1][c - 1];
            result[r][c] = value;
        }
    }
    return result;
}

inline long long count_subarrays_with_sum_any_sign(const std::vector<long long>& a, long long target) {
    std::unordered_map<long long, long long> seen{{0, 1}};
    long long prefix = 0;
    long long count = 0;
    for (long long x : a) {
        prefix += x;
        const auto it = seen.find(prefix - target);
        if (it != seen.end()) count += it->second;
        ++seen[prefix];
    }
    return count;
}

}
