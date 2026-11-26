#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace ps::graphs {

using Cell = std::pair<int, int>;

inline constexpr std::array<int, 4> kRowStep{-1, 1, 0, 0};
inline constexpr std::array<int, 4> kColumnStep{0, 0, -1, 1};
inline constexpr std::array<char, 4> kMoveName{'U', 'D', 'L', 'R'};

inline bool inside(const std::vector<std::string>& grid, int r, int c) {
    return r >= 0 && c >= 0 && r < static_cast<int>(grid.size()) && c < static_cast<int>(grid[static_cast<std::size_t>(r)].size());
}

inline std::vector<std::vector<int>> grid_distances(const std::vector<std::string>& grid, const std::vector<Cell>& sources, char wall = '#') {
    std::vector<std::vector<int>> distance(grid.size());
    for (std::size_t r = 0; r < grid.size(); ++r) distance[r].assign(grid[r].size(), -1);
    std::queue<Cell> pending;
    for (const auto& [r, c] : sources) {
        if (!inside(grid, r, c)) throw std::out_of_range("source outside the grid");
        if (grid[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == wall) continue;
        if (distance[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == 0) continue;
        distance[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] = 0;
        pending.push({r, c});
    }
    while (!pending.empty()) {
        const auto [r, c] = pending.front();
        pending.pop();
        for (std::size_t d = 0; d < 4; ++d) {
            const int nr = r + kRowStep[d];
            const int nc = c + kColumnStep[d];
            if (!inside(grid, nr, nc)) continue;
            const auto snr = static_cast<std::size_t>(nr);
            const auto snc = static_cast<std::size_t>(nc);
            if (grid[snr][snc] == wall || distance[snr][snc] != -1) continue;
            distance[snr][snc] = distance[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] + 1;
            pending.push({nr, nc});
        }
    }
    return distance;
}

inline std::string shortest_moves(const std::vector<std::string>& grid, Cell start, Cell target, char wall = '#') {
    const auto distance = grid_distances(grid, {target}, wall);
    auto [r, c] = start;
    if (!inside(grid, r, c) || distance[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == -1) return "-";
    std::string moves;
    while (distance[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] > 0) {
        for (std::size_t d = 0; d < 4; ++d) {
            const int nr = r + kRowStep[d];
            const int nc = c + kColumnStep[d];
            if (!inside(grid, nr, nc)) continue;
            if (distance[static_cast<std::size_t>(nr)][static_cast<std::size_t>(nc)] == distance[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] - 1 &&
                distance[static_cast<std::size_t>(nr)][static_cast<std::size_t>(nc)] >= 0) {
                moves.push_back(kMoveName[d]);
                r = nr;
                c = nc;
                break;
            }
        }
    }
    return moves;
}

inline int count_regions(const std::vector<std::string>& grid, char wall = '#') {
    std::vector<std::vector<bool>> seen(grid.size());
    for (std::size_t r = 0; r < grid.size(); ++r) seen[r].assign(grid[r].size(), false);
    int regions = 0;
    std::vector<Cell> stack;
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < grid[r].size(); ++c) {
            if (grid[r][c] == wall || seen[r][c]) continue;
            ++regions;
            seen[r][c] = true;
            stack.push_back({static_cast<int>(r), static_cast<int>(c)});
            while (!stack.empty()) {
                const auto [cr, cc] = stack.back();
                stack.pop_back();
                for (std::size_t d = 0; d < 4; ++d) {
                    const int nr = cr + kRowStep[d];
                    const int nc = cc + kColumnStep[d];
                    if (!inside(grid, nr, nc)) continue;
                    const auto snr = static_cast<std::size_t>(nr);
                    const auto snc = static_cast<std::size_t>(nc);
                    if (grid[snr][snc] == wall || seen[snr][snc]) continue;
                    seen[snr][snc] = true;
                    stack.push_back({nr, nc});
                }
            }
        }
    }
    return regions;
}

}
