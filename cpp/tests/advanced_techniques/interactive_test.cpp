#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

#include "advanced_techniques/interactive.hpp"

using namespace ps::advanced_techniques;

TEST_CASE("guessing a number with binary search stays within the budget") {
    std::mt19937_64 rng(14501);
    for (int iteration = 0; iteration < 1000; ++iteration) {
        const long long n = 1 + static_cast<long long>(rng() % 1'000'000'000'000ULL);
        const long long hidden = 1 + static_cast<long long>(rng() % static_cast<unsigned long long>(n));
        int questions = 0;
        const long long found = guess_number(n, [&](long long x) {
            ++questions;
            return hidden < x ? -1 : (hidden == x ? 0 : 1);
        });
        REQUIRE(found == hidden);
        int budget = 1;
        for (long long p = 1; p * 2 <= n; p *= 2) ++budget;  // ⌊log₂ n⌋ + 1
        REQUIRE(questions <= budget);
    }
}

TEST_CASE("local minimum of a hidden permutation with few questions") {
    std::mt19937_64 rng(14502);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 2000);
        std::vector<int> a(static_cast<std::size_t>(n + 2));
        std::iota(a.begin() + 1, a.end() - 1, 1);
        std::shuffle(a.begin() + 1, a.end() - 1, rng);
        a[0] = a[static_cast<std::size_t>(n + 1)] = n + 1;
        int questions = 0;
        const int i = find_local_minimum(n, [&](int index) {
            ++questions;
            return a[index];
        });
        REQUIRE(i >= 1);
        REQUIRE(i <= n);
        REQUIRE(a[i] < a[i - 1]);
        REQUIRE(a[i] < a[i + 1]);
        REQUIRE(questions <= 2 * 12);  // 2·⌈log₂ 2000⌉
    }
}

TEST_CASE("minimum and maximum with 3n/2 comparisons") {
    std::mt19937_64 rng(14503);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 100);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 1000);
        int comparisons = 0;
        const auto [lowest, highest] = min_and_max(n, [&](int i, int j) {
            ++comparisons;
            return a[i] < a[j];
        });
        REQUIRE(a[lowest] == *std::min_element(a.begin(), a.end()));
        REQUIRE(a[highest] == *std::max_element(a.begin(), a.end()));
        REQUIRE(comparisons <= (3 * n + 1) / 2 - 2 + (n == 1 ? 2 : 0));
    }
}
