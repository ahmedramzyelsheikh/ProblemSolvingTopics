#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <vector>

namespace ps::dp {

inline long long merge_piles_knuth(const std::vector<long long>& piles) {
    const int n = static_cast<int>(piles.size());
    if (n == 0) return 0;
    std::vector<long long> prefix(static_cast<std::size_t>(n) + 1, 0);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + piles[i];
    std::vector<std::vector<long long>> cost(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n), 0));
    std::vector<std::vector<int>> opt(static_cast<std::size_t>(n), std::vector<int>(static_cast<std::size_t>(n), 0));
    for (int i = 0; i < n; ++i) opt[i][i] = i;
    for (int length = 2; length <= n; ++length) {
        for (int i = 0; i + length <= n; ++i) {
            const int j = i + length - 1;
            long long best = LLONG_MAX;
            const int from = opt[i][j - 1];
            const int to = std::min(j - 1, opt[i + 1][j]);
            for (int k = from; k <= to; ++k) {
                const long long candidate = cost[i][k] + cost[k + 1][j];
                if (candidate < best) {
                    best = candidate;
                    opt[i][j] = k;
                }
            }
            cost[i][j] = best + prefix[j + 1] - prefix[i];
        }
    }
    return cost[0][n - 1];
}

inline long long min_cut_cost(long long length, std::vector<long long> cuts) {
    std::sort(cuts.begin(), cuts.end());
    cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());
    for (long long c : cuts) {
        if (c <= 0 || c >= length) throw std::invalid_argument("cuts must be strictly inside the stick");
    }
    std::vector<long long> points{0};
    points.insert(points.end(), cuts.begin(), cuts.end());
    points.push_back(length);
    const int m = static_cast<int>(points.size());
    std::vector<std::vector<long long>> cost(static_cast<std::size_t>(m), std::vector<long long>(static_cast<std::size_t>(m), 0));
    std::vector<std::vector<int>> opt(static_cast<std::size_t>(m), std::vector<int>(static_cast<std::size_t>(m), 0));
    for (int i = 0; i + 1 < m; ++i) opt[i][i + 1] = i + 1;
    for (int gap = 2; gap < m; ++gap) {
        for (int i = 0; i + gap < m; ++i) {
            const int j = i + gap;
            long long best = LLONG_MAX;
            const int from = std::max(i + 1, opt[i][j - 1]);
            const int to = std::min(j - 1, opt[i + 1][j]);
            for (int k = from; k <= to; ++k) {
                const long long candidate = cost[i][k] + cost[k][j];
                if (candidate < best) {
                    best = candidate;
                    opt[i][j] = k;
                }
            }
            cost[i][j] = best + points[j] - points[i];
        }
    }
    return cost[0][m - 1];
}

}
