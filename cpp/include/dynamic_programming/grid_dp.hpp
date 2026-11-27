#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <string>
#include <vector>

namespace ps::dp {

inline long long count_grid_paths(const std::vector<std::string>& grid, long long mod) {
    if (grid.empty() || grid[0].empty()) throw std::invalid_argument("empty grid");
    const std::size_t m = grid[0].size();
    std::vector<long long> ways(m, 0);
    for (std::size_t r = 0; r < grid.size(); ++r) {
        if (grid[r].size() != m) throw std::invalid_argument("ragged grid");
        for (std::size_t c = 0; c < m; ++c) {
            if (grid[r][c] == '*') {
                ways[c] = 0;
            } else if (r == 0 && c == 0) {
                ways[c] = 1 % mod;
            } else if (c > 0) {
                ways[c] = (ways[c] + ways[c - 1]) % mod;
            }
        }
    }
    return ways[m - 1];
}

inline long long min_path_sum(const std::vector<std::vector<long long>>& cost) {
    if (cost.empty() || cost[0].empty()) throw std::invalid_argument("empty grid");
    const std::size_t m = cost[0].size();
    std::vector<long long> best(m, LLONG_MAX);
    for (std::size_t r = 0; r < cost.size(); ++r) {
        for (std::size_t c = 0; c < m; ++c) {
            long long from = r == 0 && c == 0 ? 0 : best[c];
            if (c > 0) from = std::min(from, best[c - 1]);
            best[c] = from + cost[r][c];
        }
    }
    return best[m - 1];
}

inline int largest_square(const std::vector<std::string>& grid) {
    if (grid.empty()) return 0;
    const std::size_t m = grid[0].size();
    std::vector<int> above(m + 1, 0);
    std::vector<int> row(m + 1, 0);
    int best = 0;
    for (const auto& line : grid) {
        for (std::size_t c = 1; c <= m; ++c) {
            row[c] = line[c - 1] == '1' ? 1 + std::min({above[c], above[c - 1], row[c - 1]}) : 0;
            best = std::max(best, row[c]);
        }
        std::swap(above, row);
    }
    return best;
}

}
