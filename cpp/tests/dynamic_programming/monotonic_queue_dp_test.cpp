#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "dynamic_programming/monotonic_queue_dp.hpp"

using namespace ps::dp;

TEST_CASE("sliding-window maximum DP and bounded knapsack by residues") {
    CHECK(jump_game_max_score({1, -1, -2, 4, -7, 3}, 2) == 7);
    CHECK(jump_game_max_score({10, -5, -2, 4, 0, 3}, 3) == 17);
    CHECK(bounded_knapsack_monotone({2, 3}, {3, 4}, {3, 1}, 7) == 10);
    std::mt19937_64 rng(1101);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        const int k = 1 + static_cast<int>(rng() % 6);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 41) - 20;
        std::vector<long long> best(static_cast<std::size_t>(n), LLONG_MIN);
        best[0] = a[0];
        for (int i = 1; i < n; ++i) {
            for (int j = std::max(0, i - k); j < i; ++j) best[i] = std::max(best[i], best[j] + a[i]);
        }
        REQUIRE(jump_game_max_score(a, k) == best[n - 1]);
        const int items = 1 + static_cast<int>(rng() % 5);
        std::vector<int> w(static_cast<std::size_t>(items));
        std::vector<long long> v(static_cast<std::size_t>(items));
        std::vector<int> c(static_cast<std::size_t>(items));
        for (int i = 0; i < items; ++i) {
            w[i] = 1 + static_cast<int>(rng() % 6);
            v[i] = static_cast<long long>(rng() % 15);
            c[i] = static_cast<int>(rng() % 5);
        }
        const int cap = static_cast<int>(rng() % 40);
        std::vector<long long> plain(static_cast<std::size_t>(cap) + 1, 0);
        for (int i = 0; i < items; ++i) {
            for (int copy = 0; copy < c[i]; ++copy) {
                for (int s = cap; s >= w[i]; --s) plain[s] = std::max(plain[s], plain[s - w[i]] + v[i]);
            }
        }
        REQUIRE(bounded_knapsack_monotone(w, v, c, cap) == plain[cap]);
    }
}
