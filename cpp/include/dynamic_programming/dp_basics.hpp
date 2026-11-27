#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <vector>

namespace ps::dp {

inline void require_positive(const std::vector<int>& coins) {
    for (int c : coins) {
        if (c <= 0) throw std::invalid_argument("coin values must be positive");
    }
}

inline long long count_dice_sums(int n, long long mod) {
    if (n < 0) throw std::invalid_argument("negative sum");
    std::vector<long long> ways(static_cast<std::size_t>(n) + 1, 0);
    ways[0] = 1 % mod;
    for (int s = 1; s <= n; ++s) {
        for (int d = 1; d <= 6 && d <= s; ++d) ways[s] = (ways[s] + ways[s - d]) % mod;
    }
    return ways[n];
}

inline int min_coins(const std::vector<int>& coins, int target) {
    require_positive(coins);
    std::vector<int> best(static_cast<std::size_t>(target) + 1, INT_MAX);
    best[0] = 0;
    for (int s = 1; s <= target; ++s) {
        for (int c : coins) {
            if (c <= s && best[s - c] != INT_MAX) best[s] = std::min(best[s], best[s - c] + 1);
        }
    }
    return best[target] == INT_MAX ? -1 : best[target];
}

inline long long count_ordered_coin_sums(const std::vector<int>& coins, int target, long long mod) {
    require_positive(coins);
    std::vector<long long> ways(static_cast<std::size_t>(target) + 1, 0);
    ways[0] = 1 % mod;
    for (int s = 1; s <= target; ++s) {
        for (int c : coins) {
            if (c <= s) ways[s] = (ways[s] + ways[s - c]) % mod;
        }
    }
    return ways[target];
}

inline long long count_coin_combinations(const std::vector<int>& coins, int target, long long mod) {
    require_positive(coins);
    std::vector<long long> ways(static_cast<std::size_t>(target) + 1, 0);
    ways[0] = 1 % mod;
    for (int c : coins) {
        for (int s = c; s <= target; ++s) ways[s] = (ways[s] + ways[s - c]) % mod;
    }
    return ways[target];
}

inline int min_digit_removals(int n) {
    if (n < 0) throw std::invalid_argument("negative number");
    std::vector<int> steps(static_cast<std::size_t>(n) + 1, 0);
    for (int x = 1; x <= n; ++x) {
        int best = INT_MAX;
        for (int rest = x; rest > 0; rest /= 10) {
            const int d = rest % 10;
            if (d > 0) best = std::min(best, steps[x - d] + 1);
        }
        steps[x] = best;
    }
    return steps[n];
}

}
