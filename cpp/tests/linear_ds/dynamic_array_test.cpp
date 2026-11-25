#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "linear_ds/dynamic_array.hpp"

using namespace ps::linear_ds;

TEST_CASE("dynamic array behaves like std::vector under random operations") {
    std::mt19937_64 rng(71);
    DynamicArray<long long> mine;
    std::vector<long long> reference;
    for (int step = 0; step < 20000; ++step) {
        const auto op = rng() % 10;
        if (op < 5 || reference.empty()) {
            const auto value = static_cast<long long>(rng() % 1000);
            mine.push_back(value);
            reference.push_back(value);
        } else if (op < 7) {
            mine.pop_back();
            reference.pop_back();
        } else if (op < 8) {
            const auto index = rng() % (reference.size() + 1);
            mine.insert(index, -1);
            reference.insert(reference.begin() + static_cast<long>(index), -1);
        } else {
            const auto index = rng() % reference.size();
            mine.erase(index);
            reference.erase(reference.begin() + static_cast<long>(index));
        }
        REQUIRE(mine.size() == reference.size());
        REQUIRE(mine.capacity() >= mine.size());
    }
    for (std::size_t i = 0; i < reference.size(); ++i) REQUIRE(mine[i] == reference[i]);
}

TEST_CASE("doubling makes push_back amortised O(1)") {
    DynamicArray<int> a;
    const std::size_t n = 1'000'000;
    for (std::size_t i = 0; i < n; ++i) a.push_back(static_cast<int>(i));
    CHECK(a.size() == n);
    CHECK(a.capacity() == 1u << 20);
    CHECK(a.total_moves() < 2 * n);
    CHECK(a[n - 1] == static_cast<int>(n - 1));
}

TEST_CASE("bounds are checked") {
    DynamicArray<std::string> a;
    CHECK(a.empty());
    CHECK_THROWS_AS(a.pop_back(), std::out_of_range);
    CHECK_THROWS_AS(a.at(0), std::out_of_range);
    a.push_back("x");
    CHECK(a.back() == "x");
    CHECK_THROWS_AS(a.insert(5, "y"), std::out_of_range);
    CHECK_THROWS_AS(a.erase(1), std::out_of_range);
    a.reserve(100);
    CHECK(a.capacity() == 100);
    CHECK(a.at(0) == "x");
}

TEST_CASE("rotate left by reversals") {
    std::vector<long long> a{1, 2, 3, 4, 5, 6, 7};
    rotate_left(a, 3);
    CHECK(a == std::vector<long long>{4, 5, 6, 7, 1, 2, 3});
    rotate_left(a, 11);
    CHECK(a == std::vector<long long>{1, 2, 3, 4, 5, 6, 7});
    std::vector<long long> empty;
    rotate_left(empty, 3);
    CHECK(empty.empty());
}

TEST_CASE("spiral order of a matrix") {
    CHECK(spiral_order({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}) == std::vector<long long>{1, 2, 3, 6, 9, 8, 7, 4, 5});
    CHECK(spiral_order({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}) == std::vector<long long>{1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7});
    CHECK(spiral_order({{1}, {2}, {3}}) == std::vector<long long>{1, 2, 3});
    CHECK(spiral_order({{1, 2, 3}}) == std::vector<long long>{1, 2, 3});
    CHECK(spiral_order({}).empty());
    for (std::size_t rows = 1; rows <= 6; ++rows) {
        for (std::size_t cols = 1; cols <= 6; ++cols) {
            std::vector<std::vector<long long>> m(rows, std::vector<long long>(cols));
            long long v = 0;
            for (auto& row : m)
                for (auto& x : row) x = v++;
            auto order = spiral_order(m);
            REQUIRE(order.size() == rows * cols);
            std::sort(order.begin(), order.end());
            for (std::size_t k = 0; k < order.size(); ++k) REQUIRE(order[k] == static_cast<long long>(k));
        }
    }
}
