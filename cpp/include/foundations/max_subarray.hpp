#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace ps::foundations {

struct SubarrayResult {
    long long sum;
    std::size_t left;
    std::size_t right;
};

inline void require_non_empty(const std::vector<long long>& a) {
    if (a.empty()) throw std::invalid_argument("array must not be empty");
}

inline long long max_subarray_cubic(const std::vector<long long>& a) {
    require_non_empty(a);
    const std::size_t n = a.size();
    long long best = std::numeric_limits<long long>::min();
    for (std::size_t l = 0; l < n; ++l) {
        for (std::size_t r = l; r < n; ++r) {
            long long sum = 0;
            for (std::size_t k = l; k <= r; ++k) sum += a[k];
            best = std::max(best, sum);
        }
    }
    return best;
}

inline long long max_subarray_quadratic(const std::vector<long long>& a) {
    require_non_empty(a);
    const std::size_t n = a.size();
    long long best = std::numeric_limits<long long>::min();
    for (std::size_t l = 0; l < n; ++l) {
        long long sum = 0;
        for (std::size_t r = l; r < n; ++r) {
            sum += a[r];
            best = std::max(best, sum);
        }
    }
    return best;
}

namespace detail {

inline long long max_subarray_dc(const std::vector<long long>& a, std::size_t lo, std::size_t hi) {
    if (lo == hi) return a[lo];
    const std::size_t mid = lo + (hi - lo) / 2;
    const long long left = max_subarray_dc(a, lo, mid);
    const long long right = max_subarray_dc(a, mid + 1, hi);

    long long best_suffix = std::numeric_limits<long long>::min();
    long long sum = 0;
    for (std::size_t i = mid + 1; i-- > lo;) {
        sum += a[i];
        best_suffix = std::max(best_suffix, sum);
    }

    long long best_prefix = std::numeric_limits<long long>::min();
    sum = 0;
    for (std::size_t i = mid + 1; i <= hi; ++i) {
        sum += a[i];
        best_prefix = std::max(best_prefix, sum);
    }

    return std::max({left, right, best_suffix + best_prefix});
}

}

inline long long max_subarray_divide_and_conquer(const std::vector<long long>& a) {
    require_non_empty(a);
    return detail::max_subarray_dc(a, 0, a.size() - 1);
}

inline long long max_subarray_kadane(const std::vector<long long>& a) {
    require_non_empty(a);
    long long current = a[0];
    long long best = a[0];
    for (std::size_t i = 1; i < a.size(); ++i) {
        current = std::max(a[i], current + a[i]);
        best = std::max(best, current);
    }
    return best;
}

inline SubarrayResult max_subarray_kadane_range(const std::vector<long long>& a) {
    require_non_empty(a);
    long long current = a[0];
    std::size_t start = 0;
    SubarrayResult best{a[0], 0, 0};
    for (std::size_t i = 1; i < a.size(); ++i) {
        if (current < 0) {
            current = a[i];
            start = i;
        } else {
            current += a[i];
        }
        if (current > best.sum) best = {current, start, i};
    }
    return best;
}

}
