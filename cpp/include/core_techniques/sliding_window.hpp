#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <deque>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps::core_techniques {

inline std::vector<long long> sliding_window_max(const std::vector<long long>& a, std::size_t k) {
    if (k == 0 || k > a.size()) throw std::invalid_argument("window size must be in [1, n]");
    std::deque<std::size_t> window;
    std::vector<long long> result;
    result.reserve(a.size() - k + 1);
    for (std::size_t i = 0; i < a.size(); ++i) {
        while (!window.empty() && a[window.back()] <= a[i]) window.pop_back();
        window.push_back(i);
        if (window.front() + k <= i) window.pop_front();
        if (i + 1 >= k) result.push_back(a[window.front()]);
    }
    return result;
}

inline std::vector<long long> sliding_window_min(const std::vector<long long>& a, std::size_t k) {
    if (k == 0 || k > a.size()) throw std::invalid_argument("window size must be in [1, n]");
    std::deque<std::size_t> window;
    std::vector<long long> result;
    result.reserve(a.size() - k + 1);
    for (std::size_t i = 0; i < a.size(); ++i) {
        while (!window.empty() && a[window.back()] >= a[i]) window.pop_back();
        window.push_back(i);
        if (window.front() + k <= i) window.pop_front();
        if (i + 1 >= k) result.push_back(a[window.front()]);
    }
    return result;
}

inline std::size_t longest_unique_substring(const std::string& s) {
    std::array<std::size_t, 256> next_allowed{};
    std::size_t left = 0;
    std::size_t best = 0;
    for (std::size_t right = 0; right < s.size(); ++right) {
        const auto c = static_cast<unsigned char>(s[right]);
        left = std::max(left, next_allowed[c]);
        next_allowed[c] = right + 1;
        best = std::max(best, right - left + 1);
    }
    return best;
}

inline std::size_t shortest_subarray_with_sum_at_least(const std::vector<long long>& positive, long long target) {
    std::size_t best = std::numeric_limits<std::size_t>::max();
    long long sum = 0;
    std::size_t left = 0;
    for (std::size_t right = 0; right < positive.size(); ++right) {
        sum += positive[right];
        while (left <= right && sum >= target) {
            best = std::min(best, right - left + 1);
            sum -= positive[left++];
        }
    }
    return best == std::numeric_limits<std::size_t>::max() ? 0 : best;
}

inline std::size_t longest_subarray_with_range_at_most(const std::vector<long long>& a, long long limit) {
    std::deque<std::size_t> maxima;
    std::deque<std::size_t> minima;
    std::size_t left = 0;
    std::size_t best = 0;
    for (std::size_t right = 0; right < a.size(); ++right) {
        while (!maxima.empty() && a[maxima.back()] <= a[right]) maxima.pop_back();
        maxima.push_back(right);
        while (!minima.empty() && a[minima.back()] >= a[right]) minima.pop_back();
        minima.push_back(right);
        while (a[maxima.front()] - a[minima.front()] > limit) {
            ++left;
            if (maxima.front() < left) maxima.pop_front();
            if (minima.front() < left) minima.pop_front();
        }
        best = std::max(best, right - left + 1);
    }
    return best;
}

inline long long count_subarrays_with_at_most_k_distinct(const std::vector<long long>& a, std::size_t k) {
    std::unordered_map<long long, std::size_t> count;
    std::size_t distinct = 0;
    std::size_t left = 0;
    long long total = 0;
    for (std::size_t right = 0; right < a.size(); ++right) {
        if (count[a[right]]++ == 0) ++distinct;
        while (distinct > k) {
            if (--count[a[left]] == 0) --distinct;
            ++left;
        }
        total += static_cast<long long>(right + 1 - left);
    }
    return total;
}

inline long long count_subarrays_with_exactly_k_distinct(const std::vector<long long>& a, std::size_t k) {
    if (k == 0) return 0;
    return count_subarrays_with_at_most_k_distinct(a, k) - count_subarrays_with_at_most_k_distinct(a, k - 1);
}

}
