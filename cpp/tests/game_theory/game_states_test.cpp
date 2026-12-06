#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "game_theory/game_states.hpp"

using namespace ps::game_theory;

namespace {

bool brute_subtraction(int n, const std::vector<int>& moves) {
    for (int m : moves) {
        if (m <= n && !brute_subtraction(n - m, moves)) return true;
    }
    return false;
}

// The definition, iterated to a fixed point: Win if some move reaches Lose, Lose if all moves reach Win.
std::vector<Outcome> fixed_point(const std::vector<std::vector<int>>& moves) {
    std::vector<Outcome> value(moves.size(), Outcome::kDraw);
    bool changed = true;
    while (changed) {
        changed = false;
        for (std::size_t v = 0; v < moves.size(); ++v) {
            if (value[v] != Outcome::kDraw) continue;
            bool any_lose = false;
            bool all_win = true;
            for (int u : moves[v]) {
                any_lose = any_lose || value[u] == Outcome::kLose;
                all_win = all_win && value[u] == Outcome::kWin;
            }
            if (any_lose) value[v] = Outcome::kWin;
            else if (all_win) value[v] = Outcome::kLose;
            changed = changed || value[v] != Outcome::kDraw;
        }
    }
    return value;
}

}

TEST_CASE("subtraction games") {
    const std::vector<bool> take_123 = subtraction_game(12, {1, 2, 3});
    for (int i = 0; i <= 12; ++i) CHECK(take_123[i] == (i % 4 != 0));
    std::mt19937_64 rng(13001);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::vector<int> moves;
        for (int m = 1; m <= 6; ++m) {
            if (rng() % 2) moves.push_back(m);
        }
        const std::vector<bool> win = subtraction_game(20, moves);
        for (int i = 0; i <= 20; ++i) REQUIRE(win[i] == brute_subtraction(i, moves));
    }
}

TEST_CASE("retrograde analysis with cycles matches the fixed-point definition") {
    // 0 → 1 → 2 → 0 is a cycle with an exit 2 → 3 (terminal): 2 wins, 1 loses, 0 wins.
    const std::vector<Outcome> example = retrograde_analysis({{1}, {2}, {0, 3}, {}, {4}});
    CHECK(example == std::vector<Outcome>{Outcome::kWin, Outcome::kLose, Outcome::kWin, Outcome::kLose, Outcome::kDraw});
    std::mt19937_64 rng(13002);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 12);
        std::vector<std::vector<int>> moves(static_cast<std::size_t>(n));
        const int m = static_cast<int>(rng() % 25);
        for (int i = 0; i < m; ++i) moves[rng() % static_cast<unsigned>(n)].push_back(static_cast<int>(rng() % static_cast<unsigned>(n)));
        REQUIRE(retrograde_analysis(moves) == fixed_point(moves));
    }
}
