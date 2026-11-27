#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <functional>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "dynamic_programming/dp_basics.hpp"

using namespace ps::dp;

TEST_CASE("counting and optimising coin sums") {
    CHECK(count_dice_sums(3, 1'000'000'007) == 4);
    CHECK(min_coins({1, 5, 7}, 11) == 3);
    CHECK(min_coins({4, 6}, 7) == -1);
    CHECK(count_ordered_coin_sums({2, 3, 5}, 9, 1'000'000'007) == 8);
    CHECK(count_coin_combinations({2, 3, 5}, 9, 1'000'000'007) == 3);
    CHECK(min_digit_removals(27) == 5);
    CHECK_THROWS_AS(min_coins({0, 2}, 5), std::invalid_argument);
    std::mt19937_64 rng(901);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<int> coins;
        const int k = 1 + static_cast<int>(rng() % 4);
        for (int i = 0; i < k; ++i) coins.push_back(1 + static_cast<int>(rng() % 7));
        std::sort(coins.begin(), coins.end());
        coins.erase(std::unique(coins.begin(), coins.end()), coins.end());
        const int target = static_cast<int>(rng() % 25);
        long long ordered = 0;
        std::set<std::vector<int>> multisets;
        int fewest = INT_MAX;
        std::vector<int> used;
        std::function<void(int)> search = [&](int left) {
            if (left == 0) {
                ++ordered;
                auto sorted = used;
                std::sort(sorted.begin(), sorted.end());
                multisets.insert(sorted);
                fewest = std::min(fewest, static_cast<int>(used.size()));
                return;
            }
            for (int c : coins) {
                if (c <= left) {
                    used.push_back(c);
                    search(left - c);
                    used.pop_back();
                }
            }
        };
        search(target);
        REQUIRE(count_ordered_coin_sums(coins, target, LLONG_MAX) == ordered);
        REQUIRE(count_coin_combinations(coins, target, LLONG_MAX) == static_cast<long long>(multisets.size()));
        REQUIRE(min_coins(coins, target) == (fewest == INT_MAX ? -1 : fewest));
    }
    for (int n = 0; n <= 200; ++n) {
        std::vector<int> steps(static_cast<std::size_t>(n) + 1, 0);
        for (int x = 1; x <= n; ++x) {
            int best = INT_MAX;
            for (char ch : std::to_string(x)) {
                if (ch != '0') best = std::min(best, steps[x - (ch - '0')] + 1);
            }
            steps[x] = best;
        }
        REQUIRE(min_digit_removals(n) == steps[n]);
    }
}
