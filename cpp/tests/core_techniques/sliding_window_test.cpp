#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "core_techniques/sliding_window.hpp"

using namespace ps::core_techniques;
using Array = std::vector<long long>;

TEST_CASE("sliding window maximum and minimum") {
    const Array a{1, 3, -1, -3, 5, 3, 6, 7};
    CHECK(sliding_window_max(a, 3) == Array{3, 3, 5, 5, 6, 7});
    CHECK(sliding_window_min(a, 3) == Array{-1, -3, -3, -3, 3, 3});
    CHECK(sliding_window_max(a, 1) == a);
    CHECK_THROWS_AS(sliding_window_max(a, 0), std::invalid_argument);
    CHECK_THROWS_AS(sliding_window_min(a, 9), std::invalid_argument);

    std::mt19937_64 rng(5);
    for (int iteration = 0; iteration < 300; ++iteration) {
        Array b(1 + rng() % 25);
        for (auto& x : b) x = static_cast<long long>(rng() % 11) - 5;
        const std::size_t k = 1 + rng() % b.size();
        Array expected_max;
        Array expected_min;
        for (std::size_t i = 0; i + k <= b.size(); ++i) {
            expected_max.push_back(*std::max_element(b.begin() + static_cast<long>(i), b.begin() + static_cast<long>(i + k)));
            expected_min.push_back(*std::min_element(b.begin() + static_cast<long>(i), b.begin() + static_cast<long>(i + k)));
        }
        REQUIRE(sliding_window_max(b, k) == expected_max);
        REQUIRE(sliding_window_min(b, k) == expected_min);
    }
}

TEST_CASE("longest substring without repeating characters") {
    CHECK(longest_unique_substring("abcabcbb") == 3);
    CHECK(longest_unique_substring("bbbbb") == 1);
    CHECK(longest_unique_substring("pwwkew") == 3);
    CHECK(longest_unique_substring("") == 0);
    CHECK(longest_unique_substring("abba") == 2);
    std::mt19937_64 rng(6);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::string s(rng() % 20, 'a');
        for (auto& c : s) c = static_cast<char>('a' + rng() % 4);
        std::size_t expected = 0;
        for (std::size_t l = 0; l < s.size(); ++l) {
            std::set<char> seen;
            for (std::size_t r = l; r < s.size() && seen.insert(s[r]).second; ++r) expected = std::max(expected, r - l + 1);
        }
        REQUIRE(longest_unique_substring(s) == expected);
    }
}

TEST_CASE("shortest subarray with sum at least a target") {
    CHECK(shortest_subarray_with_sum_at_least({2, 3, 1, 2, 4, 3}, 7) == 2);
    CHECK(shortest_subarray_with_sum_at_least({1, 1, 1}, 10) == 0);
    std::mt19937_64 rng(7);
    for (int iteration = 0; iteration < 300; ++iteration) {
        Array a(rng() % 15);
        for (auto& x : a) x = 1 + static_cast<long long>(rng() % 6);
        const long long target = 1 + static_cast<long long>(rng() % 25);
        std::size_t expected = 0;
        for (std::size_t l = 0; l < a.size(); ++l) {
            long long sum = 0;
            for (std::size_t r = l; r < a.size(); ++r) {
                sum += a[r];
                if (sum >= target && (expected == 0 || r - l + 1 < expected)) expected = r - l + 1;
            }
        }
        REQUIRE(shortest_subarray_with_sum_at_least(a, target) == expected);
    }
}

TEST_CASE("longest subarray whose max minus min stays within a limit") {
    CHECK(longest_subarray_with_range_at_most({8, 2, 4, 7}, 4) == 2);
    CHECK(longest_subarray_with_range_at_most({10, 1, 2, 4, 7, 2}, 5) == 4);
    std::mt19937_64 rng(8);
    for (int iteration = 0; iteration < 300; ++iteration) {
        Array a(rng() % 20);
        for (auto& x : a) x = static_cast<long long>(rng() % 15);
        const long long limit = static_cast<long long>(rng() % 8);
        std::size_t expected = 0;
        for (std::size_t l = 0; l < a.size(); ++l) {
            long long low = a[l];
            long long high = a[l];
            for (std::size_t r = l; r < a.size(); ++r) {
                low = std::min(low, a[r]);
                high = std::max(high, a[r]);
                if (high - low <= limit) expected = std::max(expected, r - l + 1);
            }
        }
        REQUIRE(longest_subarray_with_range_at_most(a, limit) == expected);
    }
}

TEST_CASE("count subarrays with at most and exactly k distinct values") {
    CHECK(count_subarrays_with_exactly_k_distinct({1, 2, 1, 2, 3}, 2) == 7);
    CHECK(count_subarrays_with_exactly_k_distinct({1, 2, 1, 3, 4}, 3) == 3);
    std::mt19937_64 rng(9);
    for (int iteration = 0; iteration < 300; ++iteration) {
        Array a(rng() % 15);
        for (auto& x : a) x = static_cast<long long>(rng() % 4);
        const std::size_t k = rng() % 5;
        long long at_most = 0;
        long long exactly = 0;
        for (std::size_t l = 0; l < a.size(); ++l) {
            std::set<long long> seen;
            for (std::size_t r = l; r < a.size(); ++r) {
                seen.insert(a[r]);
                if (seen.size() <= k) ++at_most;
                if (seen.size() == k) ++exactly;
            }
        }
        REQUIRE(count_subarrays_with_at_most_k_distinct(a, k) == at_most);
        REQUIRE(count_subarrays_with_exactly_k_distinct(a, k) == exactly);
    }
}
