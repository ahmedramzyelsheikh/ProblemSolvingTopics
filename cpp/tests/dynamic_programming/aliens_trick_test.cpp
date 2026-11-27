#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "dynamic_programming/aliens_trick.hpp"

using namespace ps::dp;

namespace {

long long direct(const std::vector<long long>& a, int k) {
    const long long none = LLONG_MIN / 4;
    std::vector<long long> outside(static_cast<std::size_t>(k) + 1, none);
    std::vector<long long> inside(static_cast<std::size_t>(k) + 1, none);
    outside[0] = 0;
    for (long long x : a) {
        std::vector<long long> next_outside(outside.size(), none);
        std::vector<long long> next_inside(inside.size(), none);
        for (int c = 0; c <= k; ++c) {
            next_outside[c] = std::max(outside[c], inside[c]);
            if (inside[c] != none) next_inside[c] = std::max(next_inside[c], inside[c] + x);
            if (c > 0 && outside[c - 1] != none) next_inside[c] = std::max(next_inside[c], outside[c - 1] + x);
            if (c > 0 && inside[c - 1] != none) next_inside[c] = std::max(next_inside[c], inside[c - 1] + x);
        }
        outside.swap(next_outside);
        inside.swap(next_inside);
    }
    long long best = 0;
    for (int c = 0; c <= k; ++c) best = std::max({best, outside[c], inside[c]});
    return best;
}

}

TEST_CASE("Aliens trick matches the O(nk) DP for at most k subarrays") {
    CHECK(max_sum_at_most_k_subarrays({5, -2, 3, -10, 4, -1, 6}, 1) == 9);
    CHECK(max_sum_at_most_k_subarrays({5, -2, 3, -10, 4, -1, 6}, 2) == 15);
    CHECK(max_sum_at_most_k_subarrays({5, -2, 3, -10, 4, -1, 6}, 3) == 17);
    CHECK(max_sum_at_most_k_subarrays({-3, -1}, 2) == 0);
    std::mt19937_64 rng(1106);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 41) - 20;
        const int k = static_cast<int>(rng() % 8);
        REQUIRE(max_sum_at_most_k_subarrays(a, k) == direct(a, k));
    }
}
