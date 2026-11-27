#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <vector>

namespace ps::dp {

inline void check_items(std::size_t weights, std::size_t values) {
    if (weights != values) throw std::invalid_argument("one value per weight");
}

inline long long knapsack_01(const std::vector<int>& weights, const std::vector<long long>& values, int capacity) {
    check_items(weights.size(), values.size());
    std::vector<long long> best(static_cast<std::size_t>(capacity) + 1, 0);
    for (std::size_t i = 0; i < weights.size(); ++i) {
        for (int c = capacity; c >= weights[i]; --c) best[c] = std::max(best[c], best[c - weights[i]] + values[i]);
    }
    return best[capacity];
}

inline std::vector<int> knapsack_01_choice(const std::vector<int>& weights, const std::vector<long long>& values, int capacity) {
    check_items(weights.size(), values.size());
    const std::size_t n = weights.size();
    std::vector<std::vector<long long>> best(n + 1, std::vector<long long>(static_cast<std::size_t>(capacity) + 1, 0));
    for (std::size_t i = 1; i <= n; ++i) {
        for (int c = 0; c <= capacity; ++c) {
            best[i][c] = best[i - 1][c];
            if (weights[i - 1] <= c) best[i][c] = std::max(best[i][c], best[i - 1][c - weights[i - 1]] + values[i - 1]);
        }
    }
    std::vector<int> chosen;
    for (std::size_t i = n, c = static_cast<std::size_t>(capacity); i > 0; --i) {
        if (best[i][c] != best[i - 1][c]) {
            chosen.push_back(static_cast<int>(i - 1));
            c -= static_cast<std::size_t>(weights[i - 1]);
        }
    }
    std::reverse(chosen.begin(), chosen.end());
    return chosen;
}

inline long long knapsack_unbounded(const std::vector<int>& weights, const std::vector<long long>& values, int capacity) {
    check_items(weights.size(), values.size());
    std::vector<long long> best(static_cast<std::size_t>(capacity) + 1, 0);
    for (int c = 1; c <= capacity; ++c) {
        for (std::size_t i = 0; i < weights.size(); ++i) {
            if (weights[i] <= c) best[c] = std::max(best[c], best[c - weights[i]] + values[i]);
        }
    }
    return best[capacity];
}

inline long long knapsack_bounded(const std::vector<int>& weights, const std::vector<long long>& values, const std::vector<int>& counts, int capacity) {
    check_items(weights.size(), values.size());
    check_items(weights.size(), counts.size());
    std::vector<int> split_weights;
    std::vector<long long> split_values;
    for (std::size_t i = 0; i < weights.size(); ++i) {
        int left = counts[i];
        for (int take = 1; left > 0; take *= 2) {
            const int part = std::min(take, left);
            split_weights.push_back(weights[i] * part);
            split_values.push_back(values[i] * part);
            left -= part;
        }
    }
    return knapsack_01(split_weights, split_values, capacity);
}

inline std::vector<int> subset_sums(const std::vector<int>& values) {
    int total = 0;
    for (int v : values) {
        if (v < 0) throw std::invalid_argument("values must be non-negative");
        total += v;
    }
    std::vector<char> reachable(static_cast<std::size_t>(total) + 1, 0);
    reachable[0] = 1;
    for (int v : values) {
        for (int s = total; s >= v; --s) reachable[s] = static_cast<char>(reachable[s] || reachable[s - v]);
    }
    std::vector<int> sums;
    for (int s = 1; s <= total; ++s) {
        if (reachable[s]) sums.push_back(s);
    }
    return sums;
}

inline long long knapsack_by_value(const std::vector<long long>& weights, const std::vector<int>& values, long long capacity) {
    check_items(weights.size(), values.size());
    int total = 0;
    for (int v : values) total += v;
    std::vector<long long> lightest(static_cast<std::size_t>(total) + 1, LLONG_MAX);
    lightest[0] = 0;
    for (std::size_t i = 0; i < weights.size(); ++i) {
        for (int s = total; s >= values[i]; --s) {
            if (lightest[s - values[i]] != LLONG_MAX) lightest[s] = std::min(lightest[s], lightest[s - values[i]] + weights[i]);
        }
    }
    for (int s = total; s > 0; --s) {
        if (lightest[s] <= capacity) return s;
    }
    return 0;
}

}
