#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace ps::dp {

inline std::vector<int> decimal_digits(long long x) {
    std::vector<int> digits;
    do {
        digits.push_back(static_cast<int>(x % 10));
        x /= 10;
    } while (x > 0);
    std::reverse(digits.begin(), digits.end());
    return digits;
}

inline long long count_no_adjacent_equal_upto(long long x) {
    if (x < 0) return 0;
    const auto digits = decimal_digits(x);
    const int length = static_cast<int>(digits.size());
    std::vector<std::vector<long long>> memo(static_cast<std::size_t>(length) + 1, std::vector<long long>(11, -1));
    const auto go = [&](const auto& self, int pos, int last, bool tight, bool started) -> long long {
        if (pos == length) return 1;
        const int key = started ? last : 10;
        if (!tight && memo[pos][key] >= 0) return memo[pos][key];
        long long total = 0;
        const int limit = tight ? digits[pos] : 9;
        for (int d = 0; d <= limit; ++d) {
            if (started && d == last) continue;
            const bool now_started = started || d != 0;
            total += self(self, pos + 1, now_started ? d : -1, tight && d == limit, now_started);
        }
        if (!tight) memo[pos][key] = total;
        return total;
    };
    return go(go, 0, -1, true, false);
}

inline long long count_no_adjacent_equal(long long lo, long long hi) {
    if (lo > hi) return 0;
    return count_no_adjacent_equal_upto(hi) - count_no_adjacent_equal_upto(lo - 1);
}

inline long long count_digit_sum(long long n, int target) {
    if (n < 0 || target < 0) return 0;
    const auto digits = decimal_digits(n);
    const int length = static_cast<int>(digits.size());
    if (target > 9 * length) return 0;
    std::vector<std::vector<long long>> memo(static_cast<std::size_t>(length) + 1, std::vector<long long>(static_cast<std::size_t>(target) + 1, -1));
    const auto go = [&](const auto& self, int pos, int left, bool tight) -> long long {
        if (left < 0) return 0;
        if (pos == length) return left == 0 ? 1 : 0;
        if (!tight && memo[pos][left] >= 0) return memo[pos][left];
        long long total = 0;
        const int limit = tight ? digits[pos] : 9;
        for (int d = 0; d <= limit; ++d) total += self(self, pos + 1, left - d, tight && d == limit);
        if (!tight) memo[pos][left] = total;
        return total;
    };
    return go(go, 0, target, true);
}

inline long long total_digit_sum(long long n) {
    if (n < 0) return 0;
    long long total = 0;
    const int length = static_cast<int>(decimal_digits(n).size());
    for (int s = 1; s <= 9 * length; ++s) total += s * count_digit_sum(n, s);
    return total;
}

}
