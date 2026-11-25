#include <doctest/doctest.h>

#include <random>
#include <set>
#include <unordered_map>
#include <vector>

#include "linear_ds/hashing.hpp"

using namespace ps::linear_ds;

TEST_CASE("open addressing map matches unordered_map under random operations") {
    std::mt19937_64 rng(101);
    OpenAddressingMap mine;
    std::unordered_map<long long, long long> reference;
    for (int step = 0; step < 100000; ++step) {
        const auto key = static_cast<long long>(rng() % 2000) - 1000;
        const auto op = rng() % 4;
        if (op < 2) {
            const auto value = static_cast<long long>(rng());
            mine.put(key, value);
            reference[key] = value;
        } else if (op == 2) {
            REQUIRE(mine.erase(key) == (reference.erase(key) == 1));
        } else {
            const auto found = mine.get(key);
            const auto it = reference.find(key);
            REQUIRE(found.has_value() == (it != reference.end()));
            if (found) REQUIRE(*found == it->second);
        }
        REQUIRE(mine.size() == reference.size());
    }
    CHECK(mine.capacity() >= 2 * mine.size());
}

TEST_CASE("an identity hash collapses on adversarial keys; a randomised hash does not") {
    OpenAddressingMap naive(false);
    OpenAddressingMap safe(true);
    const long long n = 2000;
    for (long long i = 0; i < n; ++i) {
        naive.put(i << 20, i);
        safe.put(i << 20, i);
    }
    CHECK(naive.size() == static_cast<std::size_t>(n));
    CHECK(naive.max_probe_length() >= static_cast<std::size_t>(n / 2));
    CHECK(safe.max_probe_length() < 40);
    for (long long i = 0; i < n; ++i) {
        REQUIRE(naive.get(i << 20) == i);
        REQUIRE(safe.get(i << 20) == i);
    }
}

TEST_CASE("splitmix64 spreads consecutive keys") {
    std::set<std::uint64_t> low_bits;
    for (std::uint64_t i = 0; i < 1000; ++i) low_bits.insert(splitmix64(i) & 1023);
    CHECK(low_bits.size() > 550);
    std::unordered_map<long long, int, SafeHash> m;
    m[42] = 1;
    CHECK(m.at(42) == 1);
}

TEST_CASE("two sum with a hash map") {
    const auto found = two_sum_indices({2, 7, 11, 15}, 9);
    REQUIRE(found.has_value());
    CHECK(found->first == 0);
    CHECK(found->second == 1);
    CHECK_FALSE(two_sum_indices({1, 2, 3}, 100).has_value());
    CHECK(two_sum_indices({3, 3}, 6).has_value());
    std::mt19937_64 rng(102);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 12);
        for (auto& x : a) x = static_cast<long long>(rng() % 21) - 10;
        const auto target = static_cast<long long>(rng() % 41) - 20;
        bool exists = false;
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = i + 1; j < a.size(); ++j) exists = exists || a[i] + a[j] == target;
        const auto result = two_sum_indices(a, target);
        REQUIRE(result.has_value() == exists);
        if (result) {
            REQUIRE(result->first < result->second);
            REQUIRE(a[result->first] + a[result->second] == target);
        }
    }
}

TEST_CASE("longest run of consecutive values") {
    CHECK(longest_consecutive_run({100, 4, 200, 1, 3, 2}) == 4);
    CHECK(longest_consecutive_run({}) == 0);
    CHECK(longest_consecutive_run({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) == 9);
    std::mt19937_64 rng(103);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 15);
        for (auto& x : a) x = static_cast<long long>(rng() % 30);
        std::set<long long> s(a.begin(), a.end());
        std::size_t best = 0;
        std::size_t run = 0;
        long long previous = -100;
        for (long long x : s) {
            run = x == previous + 1 ? run + 1 : 1;
            best = std::max(best, run);
            previous = x;
        }
        REQUIRE(longest_consecutive_run(a) == best);
    }
}
