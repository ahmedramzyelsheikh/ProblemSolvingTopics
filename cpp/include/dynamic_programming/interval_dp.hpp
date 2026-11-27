#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <string>
#include <vector>

namespace ps::dp {

struct ChainOrder {
    long long cost;
    std::string order;
};

inline ChainOrder matrix_chain(const std::vector<long long>& dims) {
    if (dims.size() < 2) throw std::invalid_argument("need at least one matrix");
    const std::size_t n = dims.size() - 1;
    std::vector<std::vector<long long>> cost(n, std::vector<long long>(n, 0));
    std::vector<std::vector<std::size_t>> split(n, std::vector<std::size_t>(n, 0));
    for (std::size_t length = 2; length <= n; ++length) {
        for (std::size_t i = 0; i + length <= n; ++i) {
            const std::size_t j = i + length - 1;
            cost[i][j] = LLONG_MAX;
            for (std::size_t k = i; k < j; ++k) {
                const long long candidate = cost[i][k] + cost[k + 1][j] + dims[i] * dims[k + 1] * dims[j + 1];
                if (candidate < cost[i][j]) {
                    cost[i][j] = candidate;
                    split[i][j] = k;
                }
            }
        }
    }
    const auto render = [&](const auto& self, std::size_t i, std::size_t j) -> std::string {
        if (i == j) return "A" + std::to_string(i + 1);
        return "(" + self(self, i, split[i][j]) + self(self, split[i][j] + 1, j) + ")";
    };
    return {cost[0][n - 1], render(render, 0, n - 1)};
}

inline long long merge_piles(const std::vector<long long>& piles) {
    const std::size_t n = piles.size();
    if (n == 0) return 0;
    std::vector<long long> prefix(n + 1, 0);
    for (std::size_t i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + piles[i];
    std::vector<std::vector<long long>> cost(n, std::vector<long long>(n, 0));
    for (std::size_t length = 2; length <= n; ++length) {
        for (std::size_t i = 0; i + length <= n; ++i) {
            const std::size_t j = i + length - 1;
            long long best = LLONG_MAX;
            for (std::size_t k = i; k < j; ++k) best = std::min(best, cost[i][k] + cost[k + 1][j]);
            cost[i][j] = best + prefix[j + 1] - prefix[i];
        }
    }
    return cost[0][n - 1];
}

inline long long removal_game(const std::vector<long long>& a) {
    const std::size_t n = a.size();
    if (n == 0) return 0;
    std::vector<std::vector<long long>> diff(n, std::vector<long long>(n, 0));
    long long total = 0;
    for (std::size_t i = 0; i < n; ++i) {
        diff[i][i] = a[i];
        total += a[i];
    }
    for (std::size_t length = 2; length <= n; ++length) {
        for (std::size_t i = 0; i + length <= n; ++i) {
            const std::size_t j = i + length - 1;
            diff[i][j] = std::max(a[i] - diff[i + 1][j], a[j] - diff[i][j - 1]);
        }
    }
    return (total + diff[0][n - 1]) / 2;
}

}
