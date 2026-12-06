#pragma once

#include <optional>
#include <utility>
#include <vector>

namespace ps::game_theory {

// Nim: take any positive number of stones from one heap; whoever cannot move loses.
// Bouton's theorem: the player to move wins exactly when the XOR of the heap sizes is non-zero.
inline long long nim_sum(const std::vector<long long>& heaps) {
    long long x = 0;
    for (long long h : heaps) x ^= h;
    return x;
}

inline bool nim_first_player_wins(const std::vector<long long>& heaps) { return nim_sum(heaps) != 0; }

// A winning move (heap index, new size) — one that makes the XOR zero — or nullopt in a losing position.
inline std::optional<std::pair<int, long long>> nim_winning_move(const std::vector<long long>& heaps) {
    const long long x = nim_sum(heaps);
    if (x == 0) return std::nullopt;
    for (std::size_t i = 0; i < heaps.size(); ++i) {
        const long long target = heaps[i] ^ x;
        if (target < heaps[i]) return std::pair<int, long long>{static_cast<int>(i), target};
    }
    return std::nullopt;  // unreachable: the heap with the highest bit of x always works
}

// Staircase Nim: stair i (1-based) holds stairs[i − 1] balls; a move takes any positive number of balls from a stair
// k ≥ 2 down to stair k − 1. Balls on stair 1 are out of play. Only the even stairs matter: they form a plain Nim.
inline bool staircase_nim_first_player_wins(const std::vector<long long>& stairs) {
    long long x = 0;
    for (std::size_t i = 1; i < stairs.size(); i += 2) x ^= stairs[i];
    return x != 0;
}

}
