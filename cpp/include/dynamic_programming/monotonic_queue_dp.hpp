#pragma once

#include <algorithm>
#include <deque>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::dp {

inline long long jump_game_max_score(const std::vector<long long>& a, int k) {
    if (a.empty()) throw std::invalid_argument("empty array");
    if (k < 1) throw std::invalid_argument("jump length must be positive");
    const int n = static_cast<int>(a.size());
    std::vector<long long> best(static_cast<std::size_t>(n));
    std::deque<int> window;
    best[0] = a[0];
    window.push_back(0);
    for (int i = 1; i < n; ++i) {
        while (window.front() < i - k) window.pop_front();
        best[i] = a[i] + best[window.front()];
        while (!window.empty() && best[window.back()] <= best[i]) window.pop_back();
        window.push_back(i);
    }
    return best[n - 1];
}

inline long long bounded_knapsack_monotone(const std::vector<int>& weights, const std::vector<long long>& values, const std::vector<int>& counts, int capacity) {
    if (weights.size() != values.size() || weights.size() != counts.size()) throw std::invalid_argument("one value and count per weight");
    std::vector<long long> best(static_cast<std::size_t>(capacity) + 1, 0);
    std::vector<long long> next(best.size());
    std::deque<std::pair<int, long long>> window;
    for (std::size_t item = 0; item < weights.size(); ++item) {
        const int w = weights[item];
        const long long v = values[item];
        const int c = counts[item];
        if (w <= 0) throw std::invalid_argument("weights must be positive");
        for (int r = 0; r < w && r <= capacity; ++r) {
            window.clear();
            for (int t = 0; r + t * w <= capacity; ++t) {
                const long long key = best[r + t * w] - t * v;
                while (!window.empty() && window.back().second <= key) window.pop_back();
                window.push_back({t, key});
                while (window.front().first < t - c) window.pop_front();
                next[r + t * w] = window.front().second + t * v;
            }
        }
        best.swap(next);
    }
    return best[capacity];
}

}
