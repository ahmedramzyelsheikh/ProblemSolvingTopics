#include <doctest/doctest.h>

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

#include "core_techniques/bit_manipulation.hpp"

using namespace ps::core_techniques;

TEST_CASE("single-bit tricks") {
    CHECK(popcount(0) == 0);
    CHECK(popcount(0b1011'0110) == 5);
    CHECK(popcount(~0ULL) == 64);
    CHECK(lowest_set_bit(0b1011'0100) == 0b100);
    CHECK(lowest_set_bit(0) == 0);
    CHECK(is_power_of_two(1));
    CHECK(is_power_of_two(1ULL << 63));
    CHECK_FALSE(is_power_of_two(0));
    CHECK_FALSE(is_power_of_two(12));
    CHECK(highest_bit_index(0) == -1);
    CHECK(highest_bit_index(1) == 0);
    CHECK(highest_bit_index(0b1011'0100) == 7);
    std::mt19937_64 rng(41);
    for (int iteration = 0; iteration < 1000; ++iteration) {
        const std::uint64_t x = rng() >> (rng() % 64);
        REQUIRE(popcount(x) == std::popcount(x));
        int highest = -1;
        for (int b = 0; b < 64; ++b)
            if (x >> b & 1) highest = b;
        REQUIRE(highest_bit_index(x) == highest);
    }
}

TEST_CASE("submasks are enumerated exactly once, in decreasing order") {
    CHECK(submasks(0b1011) == std::vector<std::uint32_t>{0b1011, 0b1010, 0b1001, 0b1000, 0b0011, 0b0010, 0b0001, 0});
    CHECK(submasks(0) == std::vector<std::uint32_t>{0});
    long long total = 0;
    for (std::uint32_t mask = 0; mask < (1u << 10); ++mask) {
        const auto subs = submasks(mask);
        REQUIRE(subs.size() == (1u << std::popcount(mask)));
        for (auto s : subs) REQUIRE((s & ~mask) == 0);
        REQUIRE(std::is_sorted(subs.rbegin(), subs.rend()));
        total += static_cast<long long>(subs.size());
    }
    CHECK(total == 59049);
}

TEST_CASE("Gosper's hack lists every mask with k bits in increasing order") {
    for (int n = 0; n <= 10; ++n) {
        for (int k = 0; k <= n; ++k) {
            std::vector<std::uint32_t> expected;
            for (std::uint32_t mask = 0; mask < (1u << n); ++mask)
                if (std::popcount(mask) == k) expected.push_back(mask);
            REQUIRE(masks_with_k_bits(n, k) == expected);
        }
    }
    CHECK_THROWS_AS(masks_with_k_bits(3, 4), std::invalid_argument);
}

TEST_CASE("Gray code changes one bit per step") {
    CHECK(gray_code(3) == std::vector<std::uint32_t>{0, 1, 3, 2, 6, 7, 5, 4});
    for (int n = 0; n <= 12; ++n) {
        const auto code = gray_code(n);
        REQUIRE(std::set<std::uint32_t>(code.begin(), code.end()).size() == code.size());
        for (std::size_t i = 1; i < code.size(); ++i) REQUIRE(std::popcount(code[i] ^ code[i - 1]) == 1);
    }
}

TEST_CASE("xor of 0..n in O(1)") {
    std::uint64_t running = 0;
    for (std::uint64_t n = 0; n < 1000; ++n) {
        running ^= n;
        REQUIRE(xor_up_to(n) == running);
    }
}

TEST_CASE("apple division by enumerating subsets in Gray code order") {
    CHECK(min_subset_difference({3, 2, 7, 4, 1}) == 1);
    CHECK(min_subset_difference({}) == 0);
    CHECK(min_subset_difference({1'000'000'000}) == 1'000'000'000);
    std::mt19937_64 rng(42);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<long long> w(rng() % 12);
        for (auto& x : w) x = 1 + static_cast<long long>(rng() % 100);
        long long total = 0;
        for (auto x : w) total += x;
        long long best = total;
        for (std::uint32_t mask = 0; mask < (1u << w.size()); ++mask) {
            long long subset = 0;
            for (std::size_t k = 0; k < w.size(); ++k)
                if (mask >> k & 1) subset += w[k];
            best = std::min(best, std::llabs(total - 2 * subset));
        }
        REQUIRE(min_subset_difference(w) == best);
    }
}
