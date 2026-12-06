#include <doctest/doctest.h>

#include <algorithm>
#include <map>
#include <random>
#include <vector>

#include "game_theory/game_states.hpp"
#include "game_theory/sprague_grundy.hpp"

using namespace ps::game_theory;

namespace {

// The sum of two subtraction games played on heaps a and b, searched directly.
bool brute_pair(int a, int b, const std::vector<int>& moves, std::map<std::pair<int, int>, bool>& memo) {
    const auto it = memo.find({a, b});
    if (it != memo.end()) return it->second;
    bool win = false;
    for (int m : moves) {
        if (m <= a && !brute_pair(a - m, b, moves, memo)) win = true;
        if (m <= b && !brute_pair(a, b - m, moves, memo)) win = true;
    }
    return memo[{a, b}] = win;
}

// Grundy's game on a multiset of heaps, searched directly.
bool brute_split(std::vector<int> heaps, std::map<std::vector<int>, bool>& memo) {
    std::sort(heaps.begin(), heaps.end());
    const auto it = memo.find(heaps);
    if (it != memo.end()) return it->second;
    bool win = false;
    for (std::size_t i = 0; i < heaps.size() && !win; ++i) {
        for (int a = 1; 2 * a < heaps[i] && !win; ++a) {
            std::vector<int> next = heaps;
            next[i] = a;
            next.push_back(heaps[i] - a);
            win = !brute_split(next, memo);
        }
    }
    return memo[heaps] = win;
}

}

TEST_CASE("mex and Grundy numbers of simple games") {
    CHECK(mex({}) == 0);
    CHECK(mex({0, 1, 3}) == 2);
    CHECK(mex({1, 2}) == 0);
    CHECK(grundy_subtraction(8, {1, 2, 3}) == std::vector<int>{0, 1, 2, 3, 0, 1, 2, 3, 0});
    CHECK(grundy_split_game(8) == std::vector<int>{0, 0, 0, 1, 0, 2, 1, 0, 2});
}

TEST_CASE("Grundy value 0 means losing, and sums of games follow XOR") {
    std::mt19937_64 rng(13201);
    for (int iteration = 0; iteration < 60; ++iteration) {
        std::vector<int> moves;
        for (int m = 1; m <= 5; ++m) {
            if (rng() % 2) moves.push_back(m);
        }
        const std::vector<int> g = grundy_subtraction(15, moves);
        const std::vector<bool> win = subtraction_game(15, moves);
        for (int i = 0; i <= 15; ++i) REQUIRE((g[i] != 0) == win[i]);
        std::map<std::pair<int, int>, bool> memo;
        for (int a = 0; a <= 15; ++a) {
            for (int b = 0; b <= 15; ++b) REQUIRE(sum_first_player_wins({g[a], g[b]}) == brute_pair(a, b, moves, memo));
        }
    }
}

TEST_CASE("Grundy numbers of random DAGs and of Grundy's game") {
    std::mt19937_64 rng(13202);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 15);
        std::vector<std::vector<int>> moves(static_cast<std::size_t>(n));
        for (int v = 0; v < n; ++v) {
            for (int u = 0; u < v; ++u) {
                if (rng() % 3 == 0) moves[v].push_back(u);  // edges to smaller indices: acyclic
            }
        }
        const std::vector<int> g = grundy_of_dag(moves);
        for (int v = 0; v < n; ++v) {
            std::vector<int> options;
            for (int u : moves[v]) options.push_back(g[u]);
            REQUIRE(g[v] == mex(options));
        }
        const std::vector<Outcome> outcome = retrograde_analysis(moves);
        for (int v = 0; v < n; ++v) REQUIRE((g[v] != 0) == (outcome[v] == Outcome::kWin));
    }
    const std::vector<int> split = grundy_split_game(14);
    std::map<std::vector<int>, bool> memo;
    for (int a = 1; a <= 14; ++a) {
        REQUIRE((split[a] != 0) == brute_split({a}, memo));
        for (int b = 1; b <= 9; ++b) REQUIRE(sum_first_player_wins({split[a], split[b]}) == brute_split({a, b}, memo));
    }
}
