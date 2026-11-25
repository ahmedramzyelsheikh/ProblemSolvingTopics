#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

#include "number_theory/modular.hpp"

namespace ps::math {

enum class SolutionKind { None, Unique, Infinite };

struct LinearSystemResult {
    SolutionKind kind;
    std::vector<long long> solution;
    int rank;
};

inline LinearSystemResult solve_mod_system(std::vector<std::vector<long long>> a, std::vector<long long> b, long long p) {
    const std::size_t rows = a.size();
    const std::size_t cols = rows == 0 ? 0 : a[0].size();
    for (std::size_t r = 0; r < rows; ++r) {
        a[r].push_back(b[r]);
        for (auto& x : a[r]) x = ((x % p) + p) % p;
    }
    std::vector<int> pivot_column_of_row;
    std::size_t row = 0;
    for (std::size_t col = 0; col < cols && row < rows; ++col) {
        std::size_t pivot = row;
        while (pivot < rows && a[pivot][col] == 0) ++pivot;
        if (pivot == rows) continue;
        std::swap(a[pivot], a[row]);
        const long long inverse = number_theory::mod_inverse_prime(a[row][col], p);
        for (auto& x : a[row]) x = x * inverse % p;
        for (std::size_t r = 0; r < rows; ++r) {
            if (r == row || a[r][col] == 0) continue;
            const long long factor = a[r][col];
            for (std::size_t c = col; c <= cols; ++c) a[r][c] = ((a[r][c] - factor * a[row][c]) % p + p) % p;
        }
        pivot_column_of_row.push_back(static_cast<int>(col));
        ++row;
    }
    const int rank = static_cast<int>(row);
    for (std::size_t r = row; r < rows; ++r) {
        if (a[r][cols] != 0) return {SolutionKind::None, {}, rank};
    }
    std::vector<long long> solution(cols, 0);
    for (std::size_t r = 0; r < row; ++r) solution[static_cast<std::size_t>(pivot_column_of_row[r])] = a[r][cols];
    return {static_cast<std::size_t>(rank) == cols ? SolutionKind::Unique : SolutionKind::Infinite, solution, rank};
}

inline std::vector<double> solve_real_system(std::vector<std::vector<double>> a, std::vector<double> b) {
    const std::size_t n = a.size();
    for (std::size_t r = 0; r < n; ++r) {
        if (a[r].size() != n) throw std::invalid_argument("matrix must be square");
        a[r].push_back(b[r]);
    }
    for (std::size_t col = 0; col < n; ++col) {
        std::size_t pivot = col;
        for (std::size_t r = col + 1; r < n; ++r) {
            if (std::abs(a[r][col]) > std::abs(a[pivot][col])) pivot = r;
        }
        if (std::abs(a[pivot][col]) < 1e-12) throw std::domain_error("matrix is singular");
        std::swap(a[pivot], a[col]);
        for (std::size_t r = 0; r < n; ++r) {
            if (r == col) continue;
            const double factor = a[r][col] / a[col][col];
            for (std::size_t c = col; c <= n; ++c) a[r][c] -= factor * a[col][c];
        }
    }
    std::vector<double> x(n);
    for (std::size_t i = 0; i < n; ++i) x[i] = a[i][n] / a[i][i];
    return x;
}

class XorBasis {
public:
    bool insert(std::uint64_t x) {
        for (int bit = 63; bit >= 0; --bit) {
            if (!(x >> bit & 1)) continue;
            if (basis_[static_cast<std::size_t>(bit)] == 0) {
                basis_[static_cast<std::size_t>(bit)] = x;
                ++size_;
                return true;
            }
            x ^= basis_[static_cast<std::size_t>(bit)];
        }
        return false;
    }

    bool contains(std::uint64_t x) const {
        for (int bit = 63; bit >= 0; --bit) {
            if (x >> bit & 1) x ^= basis_[static_cast<std::size_t>(bit)];
        }
        return x == 0;
    }

    std::uint64_t max_xor(std::uint64_t start = 0) const {
        for (int bit = 63; bit >= 0; --bit) start = std::max(start, start ^ basis_[static_cast<std::size_t>(bit)]);
        return start;
    }

    int size() const { return size_; }

private:
    std::uint64_t basis_[64] = {};
    int size_ = 0;
};

}
