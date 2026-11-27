#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <vector>

namespace ps::dp {

template <class Cost>
long long partition_min_cost(int n, int groups, Cost cost) {
    if (groups < 1 || groups > n) throw std::invalid_argument("need 1 ≤ groups ≤ n");
    const long long none = LLONG_MAX;
    std::vector<long long> previous(static_cast<std::size_t>(n) + 1, none);
    std::vector<long long> current(static_cast<std::size_t>(n) + 1, none);
    for (int j = 1; j <= n; ++j) previous[j] = cost(0, j);
    const auto solve = [&](const auto& self, int lo, int hi, int opt_lo, int opt_hi) -> void {
        if (lo > hi) return;
        const int mid = lo + (hi - lo) / 2;
        long long best = none;
        int best_split = opt_lo;
        for (int i = opt_lo; i <= std::min(mid - 1, opt_hi); ++i) {
            if (previous[i] == none) continue;
            const long long candidate = previous[i] + cost(i, mid);
            if (candidate < best) {
                best = candidate;
                best_split = i;
            }
        }
        current[mid] = best;
        self(self, lo, mid - 1, opt_lo, best_split);
        self(self, mid + 1, hi, best_split, opt_hi);
    };
    for (int g = 2; g <= groups; ++g) {
        std::fill(current.begin(), current.end(), none);
        solve(solve, g, n, g - 1, n - 1);
        previous.swap(current);
    }
    return previous[n];
}

inline long long min_sum_of_squared_groups(const std::vector<long long>& a, int groups) {
    const int n = static_cast<int>(a.size());
    std::vector<long long> prefix(static_cast<std::size_t>(n) + 1, 0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
    return partition_min_cost(n, groups, [&](int i, int j) {
        const long long s = prefix[j] - prefix[i];
        return s * s;
    });
}

}
