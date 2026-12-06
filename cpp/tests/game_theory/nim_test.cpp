#include <doctest/doctest.h>

#include <map>
#include <random>
#include <vector>

#include "game_theory/nim.hpp"

using namespace ps::game_theory;

namespace {

bool brute_nim(const std::vector<long long>& heaps, std::map<std::vector<long long>, bool>& memo) {
    const auto it = memo.find(heaps);
    if (it != memo.end()) return it->second;
    bool win = false;
    for (std::size_t i = 0; i < heaps.size() && !win; ++i) {
        for (long long take = 1; take <= heaps[i] && !win; ++take) {
            std::vector<long long> next = heaps;
            next[i] -= take;
            win = !brute_nim(next, memo);
        }
    }
    return memo[heaps] = win;
}

bool brute_staircase(const std::vector<long long>& stairs, std::map<std::vector<long long>, bool>& memo) {
    const auto it = memo.find(stairs);
    if (it != memo.end()) return it->second;
    bool win = false;
    for (std::size_t k = 1; k < stairs.size() && !win; ++k) {
        for (long long take = 1; take <= stairs[k] && !win; ++take) {
            std::vector<long long> next = stairs;
            next[k] -= take;
            next[k - 1] += take;
            win = !brute_staircase(next, memo);
        }
    }
    return memo[stairs] = win;
}

}

TEST_CASE("Nim: Bouton's theorem and winning moves") {
    CHECK(nim_sum({3, 4, 5}) == 2);
    CHECK(nim_first_player_wins({3, 4, 5}));
    CHECK_FALSE(nim_first_player_wins({1, 2, 3}));
    const auto move = nim_winning_move({3, 4, 5});
    REQUIRE(move.has_value());
    CHECK(move->first == 0);
    CHECK(move->second == 1);
    std::map<std::vector<long long>, bool> memo;
    std::mt19937_64 rng(13101);
    for (int iteration = 0; iteration < 500; ++iteration) {
        std::vector<long long> heaps(1 + rng() % 4);
        for (auto& h : heaps) h = static_cast<long long>(rng() % 6);
        const bool expected = brute_nim(heaps, memo);
        REQUIRE(nim_first_player_wins(heaps) == expected);
        const auto winning = nim_winning_move(heaps);
        REQUIRE(winning.has_value() == expected);
        if (winning) {
            std::vector<long long> next = heaps;
            REQUIRE(winning->second < next[winning->first]);
            next[winning->first] = winning->second;
            REQUIRE_FALSE(brute_nim(next, memo));
        }
    }
}

TEST_CASE("staircase Nim is Nim on the even stairs") {
    std::map<std::vector<long long>, bool> memo;
    std::mt19937_64 rng(13102);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> stairs(1 + rng() % 4);
        for (auto& s : stairs) s = static_cast<long long>(rng() % 4);
        REQUIRE(staircase_nim_first_player_wins(stairs) == brute_staircase(stairs, memo));
    }
}
