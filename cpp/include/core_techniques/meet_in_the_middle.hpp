#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace ps::core_techniques {

inline std::vector<long long> subset_sums(const std::vector<long long>& a) {
    if (a.size() > 25) throw std::invalid_argument("at most 25 elements");
    std::vector<long long> sums(std::size_t{1} << a.size(), 0);
    for (std::size_t mask = 1; mask < sums.size(); ++mask) {
        const int bit = std::countr_zero(mask);
        sums[mask] = sums[mask & (mask - 1)] + a[static_cast<std::size_t>(bit)];
    }
    return sums;
}

namespace detail {

inline std::pair<std::vector<long long>, std::vector<long long>> half_sums(const std::vector<long long>& a) {
    if (a.size() > 50) throw std::invalid_argument("at most 50 elements");
    const auto middle = a.begin() + static_cast<std::ptrdiff_t>(a.size() / 2);
    return {subset_sums(std::vector<long long>(a.begin(), middle)), subset_sums(std::vector<long long>(middle, a.end()))};
}

}

inline long long count_subsets_with_sum(const std::vector<long long>& a, long long target) {
    auto [left, right] = detail::half_sums(a);
    std::sort(right.begin(), right.end());
    long long count = 0;
    for (long long s : left) {
        const auto [first, last] = std::equal_range(right.begin(), right.end(), target - s);
        count += last - first;
    }
    return count;
}

inline long long closest_subset_sum(const std::vector<long long>& a, long long goal) {
    auto [left, right] = detail::half_sums(a);
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());
    long long best = std::llabs(goal);
    std::size_t i = 0;
    std::size_t j = right.size();
    while (i < left.size() && j > 0) {
        const long long sum = left[i] + right[j - 1];
        best = std::min(best, std::llabs(sum - goal));
        if (sum < goal) {
            ++i;
        } else if (sum > goal) {
            --j;
        } else {
            return 0;
        }
    }
    return best;
}

inline long long max_subset_sum_mod(const std::vector<long long>& a, long long m) {
    if (m <= 0) throw std::invalid_argument("modulus must be positive");
    auto [left, right] = detail::half_sums(a);
    for (auto& s : left) s = ((s % m) + m) % m;
    for (auto& s : right) s = ((s % m) + m) % m;
    std::sort(right.begin(), right.end());
    long long best = 0;
    for (long long x : left) {
        const auto it = std::lower_bound(right.begin(), right.end(), m - x);
        if (it != right.begin()) best = std::max(best, x + *std::prev(it));
        best = std::max(best, (x + right.back()) % m);
    }
    return best;
}

}
