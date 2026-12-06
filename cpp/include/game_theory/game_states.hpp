#pragma once

#include <queue>
#include <vector>

namespace ps::game_theory {

enum class Outcome { kLose = 0, kWin = 1, kDraw = 2 };

// Subtraction game: from n you may remove any amount in moves (if it does not go below 0); who cannot move loses.
// win[i] = the player to move from i wins with best play.
inline std::vector<bool> subtraction_game(int n, const std::vector<int>& moves) {
    std::vector<bool> win(static_cast<std::size_t>(n + 1), false);
    for (int i = 0; i <= n; ++i) {
        for (int m : moves) {
            if (m <= i && !win[i - m]) {
                win[i] = true;
                break;
            }
        }
    }
    return win;
}

// Retrograde analysis of a game graph (cycles allowed): moves[v] lists the positions reachable in one move.
// A position with no moves is lost for the player to move. Works backwards from the terminal positions:
// a position is winning if some move reaches a losing one, losing if every move reaches a winning one;
// positions never decided are draws (best play loops forever). O(V + E).
inline std::vector<Outcome> retrograde_analysis(const std::vector<std::vector<int>>& moves) {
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
            outcome[v] = Outcome::kLose;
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
                outcome[u] = Outcome::kWin;  // move to v and the opponent loses
                decided[u] = 1;
                queue.push(u);
            } else if (--remaining[u] == 0) {
                outcome[u] = Outcome::kLose;  // every move leads to a win for the opponent
                decided[u] = 1;
                queue.push(u);
            }
        }
    }
    return outcome;
}

}
