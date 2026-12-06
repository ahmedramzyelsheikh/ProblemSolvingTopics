#include <doctest/doctest.h>

#include <map>
#include <random>
#include <vector>

#include "game_theory/misere.hpp"

using namespace ps::game_theory;

namespace {

bool brute_misere_nim(const std::vector<long long>& heaps, std::map<std::vector<long long>, bool>& memo) {
    const auto it = memo.find(heaps);
    if (it != memo.end()) return it->second;
    bool any_move = false;
    bool win = false;
    for (std::size_t i = 0; i < heaps.size() && !win; ++i) {
        for (long long take = 1; take <= heaps[i] && !win; ++take) {
            any_move = true;
            std::vector<long long> next = heaps;
            next[i] -= take;
            win = !brute_misere_nim(next, memo);
        }
    }
    return memo[heaps] = any_move ? win : true;
}

bool brute_misere_subtraction(int n, const std::vector<int>& moves) {
    bool any_move = false;
    for (int m : moves) {
        if (m > n) continue;
        any_move = true;
        if (!brute_misere_subtraction(n - m, moves)) return true;
    }
    return !any_move;
}

std::vector<Outcome> misere_fixed_point(const std::vector<std::vector<int>>& moves) {
    std::vector<Outcome> value(moves.size(), Outcome::kDraw);
    for (std::size_t v = 0; v < moves.size(); ++v) {
        if (moves[v].empty()) value[v] = Outcome::kWin;
    }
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

TEST_CASE("misère Nim") {
    CHECK(misere_nim_first_player_wins({1, 1}));
    CHECK_FALSE(misere_nim_first_player_wins({1, 1, 1}));
    CHECK_FALSE(misere_nim_first_player_wins({2, 2}));
    CHECK(misere_nim_first_player_wins({1, 2}));
    std::map<std::vector<long long>, bool> memo;
    std::mt19937_64 rng(13301);
    for (int iteration = 0; iteration < 500; ++iteration) {
        std::vector<long long> heaps(1 + rng() % 4);
        for (auto& h : heaps) h = static_cast<long long>(rng() % 5);
        REQUIRE(misere_nim_first_player_wins(heaps) == brute_misere_nim(heaps, memo));
    }
}

TEST_CASE("misère subtraction games and misère retrograde analysis") {
    std::mt19937_64 rng(13302);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::vector<int> moves;
        for (int m = 1; m <= 5; ++m) {
            if (rng() % 2) moves.push_back(m);
        }
        const std::vector<bool> win = misere_subtraction_game(18, moves);
        for (int i = 0; i <= 18; ++i) REQUIRE(win[i] == brute_misere_subtraction(i, moves));
    }
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 12);
        std::vector<std::vector<int>> moves(static_cast<std::size_t>(n));
        const int m = static_cast<int>(rng() % 25);
        for (int i = 0; i < m; ++i) moves[rng() % static_cast<unsigned>(n)].push_back(static_cast<int>(rng() % static_cast<unsigned>(n)));
        REQUIRE(misere_retrograde_analysis(moves) == misere_fixed_point(moves));
    }
}
