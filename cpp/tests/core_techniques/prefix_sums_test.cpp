#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "core_techniques/prefix_sums.hpp"

using namespace ps::core_techniques;
using Array = std::vector<long long>;
using Grid = std::vector<std::vector<long long>>;

TEST_CASE("1D prefix sums answer range sums") {
    const Array a{3, 2, 4, 5, 1, 1, 5, 3};
    const PrefixSum prefix(a);
    CHECK(prefix.sum(1, 4) == 12);
    CHECK(prefix.sum(0, 7) == 24);
    CHECK(prefix.sum(5, 5) == 1);
    CHECK_THROWS_AS(prefix.sum(4, 3), std::out_of_range);
    CHECK_THROWS_AS(prefix.sum(0, 8), std::out_of_range);
    std::mt19937_64 rng(10);
    for (int iteration = 0; iteration < 200; ++iteration) {
        Array b(1 + rng() % 30);
        for (auto& x : b) x = static_cast<long long>(rng() % 201) - 100;
        const PrefixSum p(b);
        for (std::size_t l = 0; l < b.size(); ++l) {
            long long sum = 0;
            for (std::size_t r = l; r < b.size(); ++r) {
                sum += b[r];
                REQUIRE(p.sum(l, r) == sum);
            }
        }
    }
}

TEST_CASE("2D prefix sums answer rectangle sums") {
    const Grid grid{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    const PrefixSum2D prefix(grid);
    CHECK(prefix.sum(0, 0, 2, 2) == 45);
    CHECK(prefix.sum(1, 1, 2, 2) == 28);
    CHECK(prefix.sum(0, 1, 1, 2) == 16);
    CHECK_THROWS_AS(prefix.sum(0, 0, 3, 0), std::out_of_range);
    std::mt19937_64 rng(11);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const std::size_t rows = 1 + rng() % 7;
        const std::size_t cols = 1 + rng() % 7;
        Grid g(rows, Array(cols));
        for (auto& row : g)
            for (auto& x : row) x = static_cast<long long>(rng() % 21) - 10;
        const PrefixSum2D p(g);
        for (std::size_t r1 = 0; r1 < rows; ++r1)
            for (std::size_t c1 = 0; c1 < cols; ++c1)
                for (std::size_t r2 = r1; r2 < rows; ++r2)
                    for (std::size_t c2 = c1; c2 < cols; ++c2) {
                        long long sum = 0;
                        for (std::size_t r = r1; r <= r2; ++r)
                            for (std::size_t c = c1; c <= c2; ++c) sum += g[r][c];
                        REQUIRE(p.sum(r1, c1, r2, c2) == sum);
                    }
    }
}

TEST_CASE("difference array applies range additions") {
    CHECK(apply_range_adds(5, {{1, 3, 2}, {0, 1, 5}, {3, 4, -1}}) == Array{5, 7, 2, 1, -1});
    std::mt19937_64 rng(12);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::size_t n = 1 + rng() % 20;
        std::vector<RangeAdd> updates(rng() % 10);
        Array expected(n, 0);
        for (auto& u : updates) {
            u.left = rng() % n;
            u.right = u.left + rng() % (n - u.left);
            u.delta = static_cast<long long>(rng() % 21) - 10;
            for (std::size_t i = u.left; i <= u.right; ++i) expected[i] += u.delta;
        }
        REQUIRE(apply_range_adds(n, updates) == expected);
    }
    CHECK_THROWS_AS(apply_range_adds(3, {{1, 3, 1}}), std::out_of_range);
}

TEST_CASE("2D difference array applies rectangle additions") {
    std::mt19937_64 rng(13);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const std::size_t rows = 1 + rng() % 6;
        const std::size_t cols = 1 + rng() % 6;
        std::vector<RectAdd> updates(rng() % 8);
        Grid expected(rows, Array(cols, 0));
        for (auto& u : updates) {
            u.r1 = rng() % rows;
            u.r2 = u.r1 + rng() % (rows - u.r1);
            u.c1 = rng() % cols;
            u.c2 = u.c1 + rng() % (cols - u.c1);
            u.delta = static_cast<long long>(rng() % 11) - 5;
            for (std::size_t r = u.r1; r <= u.r2; ++r)
                for (std::size_t c = u.c1; c <= u.c2; ++c) expected[r][c] += u.delta;
        }
        REQUIRE(apply_rect_adds(rows, cols, updates) == expected);
    }
}

TEST_CASE("count subarrays with a given sum, any sign") {
    CHECK(count_subarrays_with_sum_any_sign({1, 1, 1}, 2) == 2);
    CHECK(count_subarrays_with_sum_any_sign({2, -1, 3, 5, -2}, 7) == 2);
    CHECK(count_subarrays_with_sum_any_sign({0, 0, 0}, 0) == 6);
    std::mt19937_64 rng(14);
    for (int iteration = 0; iteration < 300; ++iteration) {
        Array a(rng() % 20);
        for (auto& x : a) x = static_cast<long long>(rng() % 7) - 3;
        const long long target = static_cast<long long>(rng() % 9) - 4;
        long long expected = 0;
        for (std::size_t l = 0; l < a.size(); ++l) {
            long long sum = 0;
            for (std::size_t r = l; r < a.size(); ++r) {
                sum += a[r];
                if (sum == target) ++expected;
            }
        }
        REQUIRE(count_subarrays_with_sum_any_sign(a, target) == expected);
    }
}
