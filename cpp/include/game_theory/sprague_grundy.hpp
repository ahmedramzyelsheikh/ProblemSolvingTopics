#pragma once

#include <vector>

namespace ps::game_theory {

// Minimum excluded value: the smallest non-negative integer not in values.
inline int mex(const std::vector<int>& values) {
    std::vector<char> seen(values.size() + 1, 0);
    for (int v : values) {
        if (v >= 0 && v < static_cast<int>(seen.size())) seen[v] = 1;
    }
    int m = 0;
    while (seen[m]) ++m;
    return m;
}

// Grundy numbers of a subtraction game for heap sizes 0 .. n.
inline std::vector<int> grundy_subtraction(int n, const std::vector<int>& moves) {
    std::vector<int> g(static_cast<std::size_t>(n + 1), 0);
    for (int i = 1; i <= n; ++i) {
        std::vector<int> options;
        for (int m : moves) {
            if (m <= i) options.push_back(g[i - m]);
        }
        g[i] = mex(options);
    }
    return g;
}

// Grundy numbers of every position of an acyclic game graph (moves[v] = positions reachable in one move).
inline std::vector<int> grundy_of_dag(const std::vector<std::vector<int>>& moves) {
    const int n = static_cast<int>(moves.size());
    std::vector<int> g(moves.size(), -1);
    std::vector<int> stack;
    for (int start = 0; start < n; ++start) {
        if (g[start] >= 0) continue;
        stack.push_back(start);
        while (!stack.empty()) {
            const int v = stack.back();
            bool ready = true;
            for (int u : moves[v]) {
                if (g[u] < 0) {
                    stack.push_back(u);
                    ready = false;
                }
            }
            if (!ready) continue;
            stack.pop_back();
            if (g[v] >= 0) continue;
            std::vector<int> options;
            for (int u : moves[v]) options.push_back(g[u]);
            g[v] = mex(options);
        }
    }
    return g;
}

// Grundy's game: a move splits one heap into two non-empty heaps of different sizes. Values for 0 .. n, O(n²).
inline std::vector<int> grundy_split_game(int n) {
    std::vector<int> g(static_cast<std::size_t>(n + 1), 0);
    for (int i = 3; i <= n; ++i) {
        std::vector<int> options;
        for (int a = 1; 2 * a < i; ++a) options.push_back(g[a] ^ g[i - a]);
        g[i] = mex(options);
    }
    return g;
}

// A sum of independent games is won by the player to move exactly when the XOR of the Grundy values is non-zero.
inline bool sum_first_player_wins(const std::vector<int>& grundy_values) {
    int x = 0;
    for (int g : grundy_values) x ^= g;
    return x != 0;
}

}
