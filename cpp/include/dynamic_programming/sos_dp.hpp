#pragma once

#include <bit>
#include <stdexcept>
#include <vector>

namespace ps::dp {

inline int bit_count_of(std::size_t size) {
    if (size == 0 || (size & (size - 1)) != 0) throw std::invalid_argument("size must be a power of two");
    return std::countr_zero(size);
}

inline void sum_over_subsets(std::vector<long long>& f) {
    const int bits = bit_count_of(f.size());
    for (int b = 0; b < bits; ++b) {
        for (std::size_t mask = 0; mask < f.size(); ++mask) {
            if (mask >> b & 1) f[mask] += f[mask ^ (std::size_t{1} << b)];
        }
    }
}

inline void sum_over_supersets(std::vector<long long>& f) {
    const int bits = bit_count_of(f.size());
    for (int b = 0; b < bits; ++b) {
        for (std::size_t mask = 0; mask < f.size(); ++mask) {
            if (!(mask >> b & 1)) f[mask] += f[mask | (std::size_t{1} << b)];
        }
    }
}

inline void subset_mobius(std::vector<long long>& f) {
    const int bits = bit_count_of(f.size());
    for (int b = 0; b < bits; ++b) {
        for (std::size_t mask = 0; mask < f.size(); ++mask) {
            if (mask >> b & 1) f[mask] -= f[mask ^ (std::size_t{1} << b)];
        }
    }
}

struct BitCounts {
    std::vector<long long> subsets;
    std::vector<long long> supersets;
    std::vector<long long> intersecting;
};

inline BitCounts bit_problem(const std::vector<int>& values, int bits) {
    const std::size_t size = std::size_t{1} << bits;
    std::vector<long long> frequency(size, 0);
    for (int x : values) {
        if (x < 0 || static_cast<std::size_t>(x) >= size) throw std::out_of_range("value does not fit in the bit width");
        ++frequency[static_cast<std::size_t>(x)];
    }
    auto below = frequency;
    auto above = frequency;
    sum_over_subsets(below);
    sum_over_supersets(above);
    BitCounts counts;
    const long long n = static_cast<long long>(values.size());
    for (int x : values) {
        const std::size_t m = static_cast<std::size_t>(x);
        counts.subsets.push_back(below[m]);
        counts.supersets.push_back(above[m]);
        counts.intersecting.push_back(n - below[(size - 1) ^ m]);
    }
    return counts;
}

}
