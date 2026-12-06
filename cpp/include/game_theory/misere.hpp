#pragma once

#include <queue>
#include <vector>

#include "game_theory/game_states.hpp"

namespace ps::game_theory {

// Misère Nim (whoever takes the last stone loses). If every heap has at most one stone, the player to move wins
// exactly when the number of 1-heaps is even; otherwise the normal-play rule holds: XOR non-zero wins.
inline bool misere_nim_first_player_wins(const std::vector<long long>& heaps) {
    long long x = 0;
    long long ones = 0;
    bool big = false;
    for (long long h : heaps) {
        x ^= h;
        ones += h == 1;
        big = big || h > 1;
    }
    return big ? x != 0 : ones % 2 == 0;
}

// Outcomes of any game graph under misère play: a position with no moves is a WIN for the player to move (the
// opponent made the last move). Same retrograde analysis as normal play with the terminal rule flipped.
inline std::vector<Outcome> misere_retrograde_analysis(const std::vector<std::vector<int>>& moves) {
    const int n = static_cast<int>(moves.size());
    std::vector<std::vector<int>> back(moves.size());
    std::vector<int> remaining(moves.size());
    for (int v = 0; v < n; ++v) {
        remaining[v] = static_cast<int>(moves[v].size());
        for (int u : moves[v]) back[u].push_back(v);
    }
    std::vector<Outcome> outcome(moves.size(), Outcome::kDraw);
    std::vector<char> decided(moves.size(), 0);
    std::queue<int> queue;
    for (int v = 0; v < n; ++v) {
        if (remaining[v] == 0) {
            outcome[v] = Outcome::kWin;
            decided[v] = 1;
            queue.push(v);
        }
    }
    while (!queue.empty()) {
        const int v = queue.front();
        queue.pop();
        for (int u : back[v]) {
            if (decided[u]) continue;
            if (outcome[v] == Outcome::kLose) {
                outcome[u] = Outcome::kWin;
                decided[u] = 1;
                queue.push(u);
            } else if (--remaining[u] == 0) {
                outcome[u] = Outcome::kLose;
                decided[u] = 1;
                queue.push(u);
            }
        }
    }
    return outcome;
}

// Misère subtraction game: win[i] for heap sizes 0 .. n (no move possible = win).
inline std::vector<bool> misere_subtraction_game(int n, const std::vector<int>& moves) {
    std::vector<bool> win(static_cast<std::size_t>(n + 1), false);
    for (int i = 0; i <= n; ++i) {
        bool any_move = false;
        for (int m : moves) {
            if (m > i) continue;
            any_move = true;
            if (!win[i - m]) {
                win[i] = true;
                break;
            }
        }
        if (!any_move) win[i] = true;
    }
    return win;
}

}
