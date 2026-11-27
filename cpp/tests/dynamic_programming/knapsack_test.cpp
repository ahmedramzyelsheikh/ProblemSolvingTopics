#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <vector>

#include "dynamic_programming/knapsack.hpp"

using namespace ps::dp;

TEST_CASE("knapsack variants match exhaustive search") {
    CHECK(knapsack_01({4, 8, 5, 3}, {5, 12, 8, 1}, 10) == 13);
    CHECK(knapsack_01_choice({4, 8, 5, 3}, {5, 12, 8, 1}, 10) == std::vector<int>{0, 2});
    CHECK(knapsack_unbounded({3, 4}, {5, 7}, 10) == 17);
    CHECK(subset_sums({4, 2, 5, 2}) == std::vector<int>{2, 4, 5, 6, 7, 8, 9, 11, 13});
    std::mt19937_64 rng(902);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 10);
        std::vector<int> w(static_cast<std::size_t>(n));
        std::vector<long long> v(static_cast<std::size_t>(n));
        std::vector<int> cnt(static_cast<std::size_t>(n));
        std::vector<int> small_values(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            w[i] = 1 + static_cast<int>(rng() % 9);
            v[i] = static_cast<long long>(rng() % 20);
            cnt[i] = static_cast<int>(rng() % 3);
            small_values[i] = static_cast<int>(v[i]);
        }
        const int cap = static_cast<int>(rng() % 30);
        long long best = 0;
        std::set<int> sums;
        for (int mask = 0; mask < (1 << n); ++mask) {
            long long weight = 0;
            long long value = 0;
            int sum = 0;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) {
                    weight += w[i];
                    value += v[i];
                    sum += w[i];
                }
            }
            if (sum > 0) sums.insert(sum);
            if (weight <= cap) best = std::max(best, value);
        }
        REQUIRE(knapsack_01(w, v, cap) == best);
        REQUIRE(knapsack_by_value(std::vector<long long>(w.begin(), w.end()), small_values, cap) == best);
        const auto chosen = knapsack_01_choice(w, v, cap);
        long long chosen_weight = 0;
        long long chosen_value = 0;
        for (int i : chosen) {
            chosen_weight += w[i];
            chosen_value += v[i];
        }
        REQUIRE(chosen_weight <= cap);
        REQUIRE(chosen_value == best);
        REQUIRE(subset_sums(w) == std::vector<int>(sums.begin(), sums.end()));
        std::vector<long long> unbounded(static_cast<std::size_t>(cap) + 1, 0);
        for (int c = 0; c <= cap; ++c) {
            for (int i = 0; i < n; ++i) {
                if (w[i] <= c) unbounded[c] = std::max(unbounded[c], unbounded[c - w[i]] + v[i]);
            }
        }
        REQUIRE(knapsack_unbounded(w, v, cap) == unbounded[cap]);
        long long bounded = 0;
        std::vector<int> take(static_cast<std::size_t>(n), 0);
        while (true) {
            long long weight = 0;
            long long value = 0;
            for (int i = 0; i < n; ++i) {
                weight += static_cast<long long>(w[i]) * take[i];
                value += v[i] * take[i];
            }
            if (weight <= cap) bounded = std::max(bounded, value);
            int i = 0;
            while (i < n && take[i] == cnt[i]) take[i++] = 0;
            if (i == n) break;
            ++take[i];
        }
        REQUIRE(knapsack_bounded(w, v, cnt, cap) == bounded);
    }
}
