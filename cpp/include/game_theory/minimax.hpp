#pragma once

#include <algorithm>
#include <array>
#include <climits>
#include <string>
#include <vector>

namespace ps::game_theory {

// An explicit game tree: children[v] are the positions after each move; a leaf has a value (from the maximiser's view).
struct GameTree {
    std::vector<std::vector<int>> children;
    std::vector<int> value;
};

// Plain minimax: the maximiser and the minimiser alternate. visited counts evaluated nodes.
inline int minimax(const GameTree& tree, int node, bool maximizing, long long& visited) {
    ++visited;
    if (tree.children[node].empty()) return tree.value[node];
    int best = maximizing ? INT_MIN : INT_MAX;
    for (int child : tree.children[node]) {
        const int v = minimax(tree, child, !maximizing, visited);
        best = maximizing ? std::max(best, v) : std::min(best, v);
    }
    return best;
}

// Alpha-beta pruning: same value as minimax; alpha = best already guaranteed to the maximiser, beta = to the minimiser.
// A subtree is cut as soon as alpha ≥ beta, because the player above would never let play reach it.
inline int alpha_beta(const GameTree& tree, int node, int alpha, int beta, bool maximizing, long long& visited) {
    ++visited;
    if (tree.children[node].empty()) return tree.value[node];
    if (maximizing) {
        int best = INT_MIN;
        for (int child : tree.children[node]) {
            best = std::max(best, alpha_beta(tree, child, alpha, beta, false, visited));
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;
        }
        return best;
    }
    int best = INT_MAX;
    for (int child : tree.children[node]) {
        best = std::min(best, alpha_beta(tree, child, alpha, beta, true, visited));
        beta = std::min(beta, best);
        if (alpha >= beta) break;
    }
    return best;
}

// Tic-tac-toe with alpha-beta: +1 if X wins, 0 draw, −1 if O wins, with best play from this board.
// board: 9 characters 'X', 'O' or '.', row by row; to_move: 'X' or 'O'.
inline int tic_tac_toe_value(std::string board, char to_move, int alpha = -1, int beta = 1) {
    static constexpr std::array<std::array<int, 3>, 8> lines{{{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}}};
    for (const auto& l : lines) {
        if (board[l[0]] != '.' && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]]) return board[l[0]] == 'X' ? 1 : -1;
    }
    if (board.find('.') == std::string::npos) return 0;
    const bool maximizing = to_move == 'X';
    int best = maximizing ? -2 : 2;
    for (int cell = 0; cell < 9; ++cell) {
        if (board[cell] != '.') continue;
        board[cell] = to_move;
        const int v = tic_tac_toe_value(board, maximizing ? 'O' : 'X', alpha, beta);
        board[cell] = '.';
        if (maximizing) {
            best = std::max(best, v);
            alpha = std::max(alpha, v);
        } else {
            best = std::min(best, v);
            beta = std::min(beta, v);
        }
        if (alpha >= beta) break;
    }
    return best;
}

// "Take a number from either end": both players maximise their own total. Returns (first player's total) −
// (second player's total) with best play — minimax over intervals, memoised as an O(n²) interval DP.
inline long long end_game_difference(const std::vector<long long>& a) {
    const int n = static_cast<int>(a.size());
    if (n == 0) return 0;
    std::vector<std::vector<long long>> best(a.size(), std::vector<long long>(a.size(), 0));
    for (int i = n - 1; i >= 0; --i) {
        best[i][i] = a[i];
        for (int j = i + 1; j < n; ++j) best[i][j] = std::max(a[i] - best[i + 1][j], a[j] - best[i][j - 1]);
    }
    return best[0][n - 1];
}

}
