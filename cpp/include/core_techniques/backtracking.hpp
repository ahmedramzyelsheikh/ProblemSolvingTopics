#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace ps::core_techniques {

namespace detail {

inline void subsets(const std::vector<long long>& a, std::size_t index, std::vector<long long>& path,
                    std::vector<std::vector<long long>>& out) {
    if (index == a.size()) {
        out.push_back(path);
        return;
    }
    subsets(a, index + 1, path, out);
    path.push_back(a[index]);
    subsets(a, index + 1, path, out);
    path.pop_back();
}

inline void permutations(const std::string& s, std::vector<bool>& used, std::string& path, std::vector<std::string>& out) {
    if (path.size() == s.size()) {
        out.push_back(path);
        return;
    }
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (used[i] || (i > 0 && s[i] == s[i - 1] && !used[i - 1])) continue;
        used[i] = true;
        path.push_back(s[i]);
        permutations(s, used, path, out);
        path.pop_back();
        used[i] = false;
    }
}

inline void combinations(int n, int k, int next, std::vector<int>& path, std::vector<std::vector<int>>& out) {
    if (static_cast<int>(path.size()) == k) {
        out.push_back(path);
        return;
    }
    const int still_needed = k - static_cast<int>(path.size());
    for (int value = next; value <= n - still_needed + 1; ++value) {
        path.push_back(value);
        combinations(n, k, value + 1, path, out);
        path.pop_back();
    }
}

inline void combination_sum(const std::vector<long long>& candidates, std::size_t start, long long remaining,
                            std::vector<long long>& path, std::vector<std::vector<long long>>& out) {
    if (remaining == 0) {
        out.push_back(path);
        return;
    }
    for (std::size_t i = start; i < candidates.size() && candidates[i] <= remaining; ++i) {
        path.push_back(candidates[i]);
        combination_sum(candidates, i, remaining - candidates[i], path, out);
        path.pop_back();
    }
}

inline long long count_queens(const std::vector<std::uint32_t>& free_columns, std::size_t row, std::uint32_t columns,
                              std::uint64_t diagonals, std::uint64_t anti_diagonals) {
    const std::size_t n = free_columns.size();
    if (row == n) return 1;
    long long count = 0;
    std::uint32_t options = free_columns[row] & ~columns;
    while (options != 0) {
        const std::uint32_t bit = options & (~options + 1);
        options ^= bit;
        const int column = std::countr_zero(bit);
        const std::uint64_t d = 1ULL << (row + static_cast<std::size_t>(column));
        const std::uint64_t ad = 1ULL << (row + n - 1 - static_cast<std::size_t>(column));
        if ((diagonals & d) || (anti_diagonals & ad)) continue;
        count += count_queens(free_columns, row + 1, columns | bit, diagonals | d, anti_diagonals | ad);
    }
    return count;
}

inline void hanoi(int n, int from, int to, int via, std::vector<std::pair<int, int>>& moves) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to, moves);
    moves.emplace_back(from, to);
    hanoi(n - 1, via, to, from, moves);
}

}

inline std::vector<std::vector<long long>> subsets(const std::vector<long long>& a) {
    std::vector<std::vector<long long>> out;
    std::vector<long long> path;
    detail::subsets(a, 0, path, out);
    return out;
}

inline std::vector<std::string> unique_permutations(std::string s) {
    std::sort(s.begin(), s.end());
    std::vector<std::string> out;
    std::vector<bool> used(s.size(), false);
    std::string path;
    detail::permutations(s, used, path, out);
    return out;
}

inline std::vector<std::vector<int>> combinations(int n, int k) {
    if (k < 0 || k > n) throw std::invalid_argument("need 0 <= k <= n");
    std::vector<std::vector<int>> out;
    std::vector<int> path;
    detail::combinations(n, k, 1, path, out);
    return out;
}

inline std::vector<std::vector<long long>> combination_sum(std::vector<long long> candidates, long long target) {
    for (long long c : candidates) {
        if (c <= 0) throw std::invalid_argument("candidates must be positive");
    }
    std::sort(candidates.begin(), candidates.end());
    candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());
    std::vector<std::vector<long long>> out;
    std::vector<long long> path;
    detail::combination_sum(candidates, 0, target, path, out);
    return out;
}

inline long long count_queens(const std::vector<std::string>& board) {
    const std::size_t n = board.size();
    if (n > 20) throw std::invalid_argument("board too large");
    std::vector<std::uint32_t> free_columns(n, 0);
    for (std::size_t r = 0; r < n; ++r) {
        if (board[r].size() != n) throw std::invalid_argument("board must be square");
        for (std::size_t c = 0; c < n; ++c) {
            if (board[r][c] == '.') free_columns[r] |= 1u << c;
        }
    }
    return detail::count_queens(free_columns, 0, 0, 0, 0);
}

using SudokuGrid = std::array<std::array<int, 9>, 9>;

class SudokuSolver {
public:
    explicit SudokuSolver(SudokuGrid& grid) : grid_(grid) {}

    bool solve() {
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                const int value = grid_[r][c];
                if (value < 0 || value > 9) return false;
                if (value == 0) continue;
                const int bit = 1 << value;
                if ((rows_[r] | columns_[c] | boxes_[box(r, c)]) & bit) return false;
                place(r, c, value);
            }
        }
        return search();
    }

private:
    SudokuGrid& grid_;
    std::array<int, 9> rows_{};
    std::array<int, 9> columns_{};
    std::array<int, 9> boxes_{};

    static int box(int r, int c) { return (r / 3) * 3 + c / 3; }

    void place(int r, int c, int value) {
        const int bit = 1 << value;
        grid_[r][c] = value;
        rows_[r] |= bit;
        columns_[c] |= bit;
        boxes_[box(r, c)] |= bit;
    }

    void remove(int r, int c, int value) {
        const int bit = 1 << value;
        grid_[r][c] = 0;
        rows_[r] &= ~bit;
        columns_[c] &= ~bit;
        boxes_[box(r, c)] &= ~bit;
    }

    bool search() {
        int best_r = -1;
        int best_c = -1;
        int best_options = 0;
        int best_count = 10;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (grid_[r][c] != 0) continue;
                const int options = ~(rows_[r] | columns_[c] | boxes_[box(r, c)]) & 0x3FE;
                const int count = std::popcount(static_cast<unsigned>(options));
                if (count < best_count) {
                    best_r = r;
                    best_c = c;
                    best_options = options;
                    best_count = count;
                }
            }
        }
        if (best_r < 0) return true;
        for (int value = 1; value <= 9; ++value) {
            if (!(best_options & (1 << value))) continue;
            place(best_r, best_c, value);
            if (search()) return true;
            remove(best_r, best_c, value);
        }
        return false;
    }
};

inline bool solve_sudoku(SudokuGrid& grid) {
    SudokuGrid copy = grid;
    SudokuSolver solver(copy);
    if (!solver.solve()) return false;
    grid = copy;
    return true;
}

inline std::vector<std::pair<int, int>> tower_of_hanoi(int n) {
    if (n < 0 || n > 25) throw std::invalid_argument("need 0 <= n <= 25");
    std::vector<std::pair<int, int>> moves;
    detail::hanoi(n, 1, 3, 2, moves);
    return moves;
}

}
