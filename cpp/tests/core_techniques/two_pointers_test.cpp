#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <random>
#include <set>
#include <vector>

#include "core_techniques/two_pointers.hpp"

using namespace ps::core_techniques;
using Array = std::vector<long long>;

namespace {

Array random_array(std::mt19937_64& rng, std::size_t max_n, long long low, long long high) {
    Array a(rng() % (max_n + 1));
    for (auto& x : a) x = low + static_cast<long long>(rng() % static_cast<unsigned long long>(high - low + 1));
    return a;
}

}

TEST_CASE("pair with sum on a sorted array") {
    const Array a{1, 2, 4, 7, 11, 15};
    const auto found = pair_with_sum(a, 15);
    REQUIRE(found.has_value());
    CHECK(a[found->first] + a[found->second] == 15);
    CHECK(found->first < found->second);
    CHECK_FALSE(pair_with_sum(a, 100).has_value());
    CHECK_FALSE(pair_with_sum({5}, 10).has_value());

    std::mt19937_64 rng(1);
    for (int iteration = 0; iteration < 500; ++iteration) {
        Array s = random_array(rng, 12, -10, 10);
        std::sort(s.begin(), s.end());
        const long long target = static_cast<long long>(rng() % 41) - 20;
        bool exists = false;
        for (std::size_t i = 0; i < s.size(); ++i)
            for (std::size_t j = i + 1; j < s.size(); ++j)
                if (s[i] + s[j] == target) exists = true;
        const auto result = pair_with_sum(s, target);
        REQUIRE(result.has_value() == exists);
        if (result) REQUIRE(s[result->first] + s[result->second] == target);
    }
}

TEST_CASE("count pairs with sum at most a limit") {
    std::mt19937_64 rng(2);
    for (int iteration = 0; iteration < 500; ++iteration) {
        Array s = random_array(rng, 15, -10, 10);
        std::sort(s.begin(), s.end());
        const long long limit = static_cast<long long>(rng() % 41) - 20;
        long long expected = 0;
        for (std::size_t i = 0; i < s.size(); ++i)
            for (std::size_t j = i + 1; j < s.size(); ++j)
                if (s[i] + s[j] <= limit) ++expected;
        REQUIRE(count_pairs_with_sum_at_most(s, limit) == expected);
    }
}

TEST_CASE("count subarrays with a given sum of positive numbers") {
    CHECK(count_subarrays_with_sum_positive({2, 4, 1, 2, 7}, 7) == 3);
    CHECK(count_subarrays_with_sum_positive({1, 2, 3}, 0) == 0);
    std::mt19937_64 rng(3);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const Array a = random_array(rng, 15, 1, 5);
        const long long target = static_cast<long long>(rng() % 15);
        long long expected = 0;
        for (std::size_t l = 0; l < a.size(); ++l) {
            long long sum = 0;
            for (std::size_t r = l; r < a.size(); ++r) {
                sum += a[r];
                if (sum == target) ++expected;
            }
        }
        REQUIRE(count_subarrays_with_sum_positive(a, target) == expected);
    }
}

TEST_CASE("three sum returns each unique triplet once") {
    const auto result = three_sum({-1, 0, 1, 2, -1, -4}, 0);
    const std::vector<std::array<long long, 3>> expected{{-1, -1, 2}, {-1, 0, 1}};
    CHECK(result == expected);
    CHECK(three_sum({0, 0, 0, 0}, 0).size() == 1);
    std::mt19937_64 rng(4);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const Array a = random_array(rng, 10, -5, 5);
        const long long target = static_cast<long long>(rng() % 7) - 3;
        std::set<std::array<long long, 3>> brute;
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = i + 1; j < a.size(); ++j)
                for (std::size_t k = j + 1; k < a.size(); ++k)
                    if (a[i] + a[j] + a[k] == target) {
                        std::array<long long, 3> t{a[i], a[j], a[k]};
                        std::sort(t.begin(), t.end());
                        brute.insert(t);
                    }
        const auto actual = three_sum(a, target);
        REQUIRE(actual.size() == brute.size());
        REQUIRE(std::set<std::array<long long, 3>>(actual.begin(), actual.end()) == brute);
    }
}

TEST_CASE("dedupe a sorted array in place") {
    Array a{1, 1, 2, 3, 3, 3, 7};
    const std::size_t length = dedupe_sorted(a);
    CHECK(length == 4);
    CHECK(Array(a.begin(), a.begin() + 4) == Array{1, 2, 3, 7});
    Array empty;
    CHECK(dedupe_sorted(empty) == 0);
}
