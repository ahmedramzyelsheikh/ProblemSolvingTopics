#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "foundations/max_subarray.hpp"

using namespace ps::foundations;

TEST_CASE("max subarray: classic example") {
    const std::vector<long long> a{-2, 1, -3, 4, -1, 2, 1, -5, 4};
    CHECK(max_subarray_cubic(a) == 6);
    CHECK(max_subarray_quadratic(a) == 6);
    CHECK(max_subarray_divide_and_conquer(a) == 6);
    CHECK(max_subarray_kadane(a) == 6);
    const auto range = max_subarray_kadane_range(a);
    CHECK(range.sum == 6);
    CHECK(range.left == 3);
    CHECK(range.right == 6);
}

TEST_CASE("max subarray: all negative picks the largest single element") {
    const std::vector<long long> a{-8, -3, -6, -2, -5, -4};
    CHECK(max_subarray_kadane(a) == -2);
    CHECK(max_subarray_divide_and_conquer(a) == -2);
    const auto range = max_subarray_kadane_range(a);
    CHECK(range.left == 3);
    CHECK(range.right == 3);
}

TEST_CASE("max subarray: single element and large values") {
    CHECK(max_subarray_kadane({7}) == 7);
    const std::vector<long long> big(200000, 1'000'000'000LL);
    CHECK(max_subarray_kadane(big) == 200'000'000'000'000LL);
}

TEST_CASE("max subarray: empty input is rejected") {
    CHECK_THROWS_AS(max_subarray_kadane({}), std::invalid_argument);
}

TEST_CASE("max subarray: all four algorithms agree on random arrays") {
    std::mt19937_64 rng(2026);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        std::vector<long long> a(n);
        for (auto& x : a) x = static_cast<long long>(rng() % 41) - 20;
        const long long expected = max_subarray_cubic(a);
        REQUIRE(max_subarray_quadratic(a) == expected);
        REQUIRE(max_subarray_divide_and_conquer(a) == expected);
        REQUIRE(max_subarray_kadane(a) == expected);
        const auto range = max_subarray_kadane_range(a);
        REQUIRE(range.sum == expected);
        long long sum = 0;
        for (auto i = range.left; i <= range.right; ++i) sum += a[i];
        REQUIRE(sum == expected);
    }
}
