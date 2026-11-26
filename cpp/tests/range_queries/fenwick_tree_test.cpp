#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "range_queries/fenwick_tree.hpp"

using namespace ps::range_queries;

TEST_CASE("Fenwick tree point updates and prefix sums") {
    FenwickTree tree(std::vector<long long>{3, 1, 4, 1, 5});
    CHECK(tree.prefix_sum(3) == 8);
    CHECK(tree.range_sum(1, 4) == 6);
    tree.add(2, 10);
    CHECK(tree.range_sum(2, 3) == 14);
    CHECK(tree.lower_bound(4) == 1);
    CHECK(tree.lower_bound(100) == 5);
    CHECK_THROWS_AS(tree.add(5, 1), std::out_of_range);
    std::mt19937_64 rng(703);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 50);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 10);
        FenwickTree f(a);
        for (int step = 0; step < 200; ++step) {
            const int i = static_cast<int>(rng() % static_cast<unsigned>(n));
            if (rng() % 2) {
                const long long d = static_cast<long long>(rng() % 10);
                f.add(i, d);
                a[static_cast<std::size_t>(i)] += d;
            }
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            const int r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
            long long s = 0;
            for (int k = l; k < r; ++k) s += a[static_cast<std::size_t>(k)];
            REQUIRE(f.range_sum(l, r) == s);
            const long long target = static_cast<long long>(rng() % 200);
            int expected = 0;
            long long prefix = 0;
            while (expected < n && prefix + a[static_cast<std::size_t>(expected)] < target) prefix += a[static_cast<std::size_t>(expected++)];
            if (target <= 0) expected = 0;
            REQUIRE(f.lower_bound(target) == expected);
        }
    }
}

TEST_CASE("range update range query Fenwick tree") {
    std::mt19937_64 rng(704);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 50);
        std::vector<long long> a(static_cast<std::size_t>(n), 0);
        RangeFenwickTree f(n);
        for (int step = 0; step < 200; ++step) {
            int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            int r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
            if (rng() % 2) {
                const long long d = static_cast<long long>(rng() % 21) - 10;
                f.range_add(l, r, d);
                for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] += d;
            }
            l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
            long long s = 0;
            for (int k = l; k < r; ++k) s += a[static_cast<std::size_t>(k)];
            REQUIRE(f.range_sum(l, r) == s);
            const int i = static_cast<int>(rng() % static_cast<unsigned>(n));
            REQUIRE(f.point_value(i) == a[static_cast<std::size_t>(i)]);
        }
    }
}

TEST_CASE("2D Fenwick tree rectangle sums") {
    std::mt19937_64 rng(705);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const int rows = 1 + static_cast<int>(rng() % 12);
        const int cols = 1 + static_cast<int>(rng() % 12);
        std::vector<std::vector<long long>> g(static_cast<std::size_t>(rows), std::vector<long long>(static_cast<std::size_t>(cols), 0));
        FenwickTree2D f(rows, cols);
        for (int step = 0; step < 200; ++step) {
            const int r = static_cast<int>(rng() % static_cast<unsigned>(rows));
            const int c = static_cast<int>(rng() % static_cast<unsigned>(cols));
            const long long d = static_cast<long long>(rng() % 9) - 4;
            f.add(r, c, d);
            g[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] += d;
            const int r1 = static_cast<int>(rng() % static_cast<unsigned>(rows + 1));
            const int r2 = r1 + static_cast<int>(rng() % static_cast<unsigned>(rows - r1 + 1));
            const int c1 = static_cast<int>(rng() % static_cast<unsigned>(cols + 1));
            const int c2 = c1 + static_cast<int>(rng() % static_cast<unsigned>(cols - c1 + 1));
            long long s = 0;
            for (int x = r1; x < r2; ++x)
                for (int y = c1; y < c2; ++y) s += g[static_cast<std::size_t>(x)][static_cast<std::size_t>(y)];
            REQUIRE(f.rectangle_sum(r1, c1, r2, c2) == s);
        }
    }
}
