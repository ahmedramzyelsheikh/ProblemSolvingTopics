#include <doctest/doctest.h>

#include <algorithm>
#include <cstdlib>
#include <random>
#include <vector>

#include "core_techniques/meet_in_the_middle.hpp"

using namespace ps::core_techniques;

namespace {

std::vector<long long> brute_sums(const std::vector<long long>& a) {
    std::vector<long long> sums;
    for (unsigned mask = 0; mask < (1u << a.size()); ++mask) {
        long long s = 0;
        for (std::size_t k = 0; k < a.size(); ++k)
            if (mask >> k & 1) s += a[k];
        sums.push_back(s);
    }
    return sums;
}

}

TEST_CASE("subset sums are indexed by mask") {
    CHECK(subset_sums({}) == std::vector<long long>{0});
    CHECK(subset_sums({1, 2, 4}) == std::vector<long long>{0, 1, 2, 3, 4, 5, 6, 7});
    CHECK(subset_sums({5, -3}) == std::vector<long long>{0, 5, -3, 2});
}

TEST_CASE("count subsets with a given sum") {
    CHECK(count_subsets_with_sum({1, 2, 3, 2}, 5) == 3);
    CHECK(count_subsets_with_sum({}, 0) == 1);
    std::vector<long long> forty(40, 1);
    CHECK(count_subsets_with_sum(forty, 20) == 137846528820LL);
    std::mt19937_64 rng(61);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 13);
        for (auto& x : a) x = static_cast<long long>(rng() % 11) - 3;
        const long long target = static_cast<long long>(rng() % 21) - 5;
        const auto sums = brute_sums(a);
        REQUIRE(count_subsets_with_sum(a, target) == std::count(sums.begin(), sums.end(), target));
    }
}

TEST_CASE("closest subset sum to a goal") {
    CHECK(closest_subset_sum({5, -7, 3, 5}, 6) == 0);
    CHECK(closest_subset_sum({7, -9, 15, -2}, -5) == 1);
    CHECK(closest_subset_sum({1, 2, 3}, -7) == 7);
    std::mt19937_64 rng(62);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 13);
        for (auto& x : a) x = static_cast<long long>(rng() % 41) - 20;
        const long long goal = static_cast<long long>(rng() % 101) - 50;
        long long best = std::llabs(goal);
        for (long long s : brute_sums(a)) best = std::min(best, std::llabs(s - goal));
        REQUIRE(closest_subset_sum(a, goal) == best);
    }
}

TEST_CASE("maximum subset sum modulo m") {
    CHECK(max_subset_sum_mod({5, 2, 4, 1}, 4) == 3);
    CHECK(max_subset_sum_mod({199, 41, 299}, 20) == 19);
    std::mt19937_64 rng(63);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 13);
        for (auto& x : a) x = static_cast<long long>(rng() % 1000);
        const long long m = 1 + static_cast<long long>(rng() % 97);
        long long best = 0;
        for (long long s : brute_sums(a)) best = std::max(best, s % m);
        REQUIRE(max_subset_sum_mod(a, m) == best);
    }
}
