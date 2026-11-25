#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace ps::math {

class ModMatrix {
public:
    ModMatrix(std::size_t rows, std::size_t cols, long long modulus)
        : rows_(rows), cols_(cols), modulus_(modulus), data_(rows * cols, 0) {
        if (modulus < 1) throw std::invalid_argument("modulus must be positive");
    }

    static ModMatrix identity(std::size_t n, long long modulus) {
        ModMatrix m(n, n, modulus);
        for (std::size_t i = 0; i < n; ++i) m.at(i, i) = 1 % modulus;
        return m;
    }

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    long long& at(std::size_t r, std::size_t c) { return data_[r * cols_ + c]; }
    long long at(std::size_t r, std::size_t c) const { return data_[r * cols_ + c]; }

    ModMatrix operator*(const ModMatrix& other) const {
        if (cols_ != other.rows_ || modulus_ != other.modulus_) throw std::invalid_argument("incompatible matrices");
        ModMatrix result(rows_, other.cols_, modulus_);
        for (std::size_t i = 0; i < rows_; ++i) {
            for (std::size_t k = 0; k < cols_; ++k) {
                const long long a = at(i, k);
                if (a == 0) continue;
                for (std::size_t j = 0; j < other.cols_; ++j) {
                    result.at(i, j) = static_cast<long long>((result.at(i, j) + static_cast<__int128>(a) * other.at(k, j)) % modulus_);
                }
            }
        }
        return result;
    }

    ModMatrix power(long long exponent) const {
        if (rows_ != cols_) throw std::invalid_argument("matrix must be square");
        if (exponent < 0) throw std::invalid_argument("exponent must be non-negative");
        ModMatrix result = identity(rows_, modulus_);
        ModMatrix base = *this;
        while (exponent > 0) {
            if (exponent & 1) result = result * base;
            base = base * base;
            exponent >>= 1;
        }
        return result;
    }

private:
    std::size_t rows_;
    std::size_t cols_;
    long long modulus_;
    std::vector<long long> data_;
};

inline long long linear_recurrence(const std::vector<long long>& coefficients, const std::vector<long long>& initial,
                                   long long n, long long modulus) {
    const std::size_t k = coefficients.size();
    if (k == 0 || initial.size() != k) throw std::invalid_argument("need k coefficients and k initial values");
    if (n < static_cast<long long>(k)) return ((initial[static_cast<std::size_t>(n)] % modulus) + modulus) % modulus;
    ModMatrix step(k, k, modulus);
    for (std::size_t j = 0; j < k; ++j) step.at(0, j) = ((coefficients[j] % modulus) + modulus) % modulus;
    for (std::size_t i = 1; i < k; ++i) step.at(i, i - 1) = 1 % modulus;
    const ModMatrix power = step.power(n - static_cast<long long>(k) + 1);
    long long value = 0;
    for (std::size_t j = 0; j < k; ++j) {
        const long long term = ((initial[k - 1 - j] % modulus) + modulus) % modulus;
        value = static_cast<long long>((value + static_cast<__int128>(power.at(0, j)) * term) % modulus);
    }
    return value;
}

inline long long fibonacci(long long n, long long modulus) {
    return linear_recurrence({1, 1}, {0, 1}, n, modulus);
}

inline long long count_walks(const std::vector<std::vector<int>>& adjacency, int from, int to, long long length, long long modulus) {
    const std::size_t n = adjacency.size();
    ModMatrix a(n, n, modulus);
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j) a.at(i, j) = adjacency[i][j] % modulus;
    return a.power(length).at(static_cast<std::size_t>(from), static_cast<std::size_t>(to));
}

}
