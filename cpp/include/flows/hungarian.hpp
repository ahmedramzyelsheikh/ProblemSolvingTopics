#pragma once

#include <climits>
#include <utility>
#include <vector>

namespace ps::flows {

// Hungarian algorithm (Kuhn–Munkres with potentials) for an n × m cost matrix with n ≤ m:
// assigns every row to a distinct column with minimum total cost, O(n² m).
// Returns {cost, column of every row}.
inline std::pair<long long, std::vector<int>> hungarian(const std::vector<std::vector<long long>>& cost) {
    const int n = static_cast<int>(cost.size());
    if (n == 0) return {0, {}};
    const int m = static_cast<int>(cost[0].size());
    constexpr long long kInfinity = LLONG_MAX / 4;
    // 1-based: row potentials u, column potentials v, owner[j] = row assigned to column j (0 = none).
    std::vector<long long> u(static_cast<std::size_t>(n + 1), 0);
    std::vector<long long> v(static_cast<std::size_t>(m + 1), 0);
    std::vector<int> owner(static_cast<std::size_t>(m + 1), 0);
    std::vector<int> way(static_cast<std::size_t>(m + 1), 0);
    for (int row = 1; row <= n; ++row) {
        owner[0] = row;
        int column = 0;
        std::vector<long long> best(static_cast<std::size_t>(m + 1), kInfinity);
        std::vector<char> used(static_cast<std::size_t>(m + 1), 0);
        do {
            used[column] = 1;
            const int i = owner[column];
            long long delta = kInfinity;
            int next = 0;
            for (int j = 1; j <= m; ++j) {
                if (used[j]) continue;
                const long long reduced = cost[i - 1][j - 1] - u[i] - v[j];
                if (reduced < best[j]) {
                    best[j] = reduced;
                    way[j] = column;
                }
                if (best[j] < delta) {
                    delta = best[j];
                    next = j;
                }
            }
            for (int j = 0; j <= m; ++j) {
                if (used[j]) {
                    u[owner[j]] += delta;
                    v[j] -= delta;
                } else {
                    best[j] -= delta;
                }
            }
            column = next;
        } while (owner[column] != 0);
        do {
            const int previous = way[column];
            owner[column] = owner[previous];
            column = previous;
        } while (column != 0);
    }
    std::vector<int> assignment(static_cast<std::size_t>(n), -1);
    for (int j = 1; j <= m; ++j) {
        if (owner[j] != 0) assignment[owner[j] - 1] = j - 1;
    }
    long long total = 0;
    for (int i = 0; i < n; ++i) total += cost[i][assignment[i]];
    return {total, assignment};
}

// Maximum-weight assignment: the Hungarian algorithm on negated weights.
inline std::pair<long long, std::vector<int>> max_weight_assignment(const std::vector<std::vector<long long>>& weight) {
    std::vector<std::vector<long long>> negated = weight;
    for (auto& row : negated) {
        for (auto& w : row) w = -w;
    }
    auto [cost, assignment] = hungarian(negated);
    return {-cost, assignment};
}

}
