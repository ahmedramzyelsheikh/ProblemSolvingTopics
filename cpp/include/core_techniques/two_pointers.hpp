#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace ps::core_techniques {

inline std::optional<std::pair<std::size_t, std::size_t>> pair_with_sum(const std::vector<long long>& sorted,
                                                                          long long target) {
    if (sorted.size() < 2) return std::nullopt;
    std::size_t i = 0;
    std::size_t j = sorted.size() - 1;
    while (i < j) {
        const long long sum = sorted[i] + sorted[j];
        if (sum == target) return std::make_pair(i, j);
        if (sum < target) {
            ++i;
        } else {
            --j;
        }
    }
    return std::nullopt;
}

inline long long count_pairs_with_sum_at_most(const std::vector<long long>& sorted, long long limit) {
    if (sorted.size() < 2) return 0;
    long long count = 0;
    std::size_t i = 0;
    std::size_t j = sorted.size() - 1;
    while (i < j) {
        if (sorted[i] + sorted[j] <= limit) {
            count += static_cast<long long>(j - i);
            ++i;
        } else {
            --j;
        }
    }
    return count;
}

inline long long count_subarrays_with_sum_positive(const std::vector<long long>& positive, long long target) {
    long long count = 0;
    long long sum = 0;
    std::size_t left = 0;
    for (std::size_t right = 0; right < positive.size(); ++right) {
        sum += positive[right];
        while (sum > target && left <= right) sum -= positive[left++];
        if (sum == target && left <= right) ++count;
    }
    return count;
}

inline std::vector<std::array<long long, 3>> three_sum(std::vector<long long> a, long long target) {
    std::sort(a.begin(), a.end());
    std::vector<std::array<long long, 3>> result;
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 2 < n; ++i) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        std::size_t j = i + 1;
        std::size_t k = n - 1;
        while (j < k) {
            const long long sum = a[i] + a[j] + a[k];
            if (sum < target) {
                ++j;
            } else if (sum > target) {
                --k;
            } else {
                result.push_back({a[i], a[j], a[k]});
                const long long left_value = a[j];
                const long long right_value = a[k];
                while (j < k && a[j] == left_value) ++j;
                while (j < k && a[k] == right_value) --k;
            }
        }
    }
    return result;
}

inline std::size_t dedupe_sorted(std::vector<long long>& sorted) {
    if (sorted.empty()) return 0;
    std::size_t slow = 1;
    for (std::size_t fast = 1; fast < sorted.size(); ++fast) {
        if (sorted[fast] != sorted[slow - 1]) sorted[slow++] = sorted[fast];
    }
    return slow;
}

}
