#pragma once

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace ps::dp {

inline long long count_domino_tilings(std::vector<std::string> grid, long long mod) {
    if (grid.empty()) return 1 % mod;
    std::size_t rows = grid.size();
    std::size_t cols = grid[0].size();
    for (const auto& row : grid) {
        if (row.size() != cols) throw std::invalid_argument("ragged grid");
    }
    if (cols > rows) {
        std::vector<std::string> turned(cols, std::string(rows, '.'));
        for (std::size_t r = 0; r < rows; ++r) {
            for (std::size_t c = 0; c < cols; ++c) turned[c][r] = grid[r][c];
        }
        grid.swap(turned);
        std::swap(rows, cols);
    }
    if (cols > 20) throw std::invalid_argument("profile too wide");
    const std::size_t states = std::size_t{1} << cols;
    std::vector<long long> ways(states, 0);
    ways[0] = 1 % mod;
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < cols; ++c) {
            std::vector<long long> next(states, 0);
            const std::size_t bit = std::size_t{1} << c;
            const bool blocked = grid[r][c] != '.';
            for (std::size_t mask = 0; mask < states; ++mask) {
                const long long w = ways[mask];
                if (w == 0) continue;
                if (mask & bit) {
                    if (!blocked) next[mask ^ bit] = (next[mask ^ bit] + w) % mod;
                    continue;
                }
                if (blocked) {
                    next[mask] = (next[mask] + w) % mod;
                    continue;
                }
                if (r + 1 < rows && grid[r + 1][c] == '.') next[mask | bit] = (next[mask | bit] + w) % mod;
                if (c + 1 < cols && grid[r][c + 1] == '.' && !(mask & (bit << 1))) {
                    next[mask | (bit << 1)] = (next[mask | (bit << 1)] + w) % mod;
                }
            }
            ways.swap(next);
        }
    }
    return ways[0];
}

inline long long count_domino_tilings(int rows, int cols, long long mod) {
    if (rows < 0 || cols < 0) throw std::invalid_argument("negative size");
    if (rows == 0 || cols == 0) return 1 % mod;
    return count_domino_tilings(std::vector<std::string>(static_cast<std::size_t>(rows), std::string(static_cast<std::size_t>(cols), '.')), mod);
}

}
