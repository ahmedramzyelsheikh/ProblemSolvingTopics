#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "range_queries/lazy_segment_tree.hpp"

using namespace ps::range_queries;

TEST_CASE("lazy segment tree with range add and range assign") {
    LazySegmentTree tree(std::vector<long long>{1, 2, 3, 4, 5});
    tree.range_add(1, 4, 10);
    CHECK(tree.sum(0, 5) == 45);
    tree.range_assign(2, 5, 7);
    CHECK(tree.sum(0, 5) == 1 + 12 + 21);
    CHECK(tree.min(0, 5) == 1);
    CHECK(tree.max(1, 3) == 12);
    CHECK_THROWS_AS(tree.sum(2, 2), std::out_of_range);
    std::mt19937_64 rng(707);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 21) - 10;
        LazySegmentTree t(a);
        for (int step = 0; step < 200; ++step) {
            int l = static_cast<int>(rng() % static_cast<unsigned>(n));
            int r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            const long long v = static_cast<long long>(rng() % 21) - 10;
            if (rng() % 2) {
                t.range_add(l, r, v);
                for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] += v;
            } else {
                t.range_assign(l, r, v);
                for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] = v;
            }
            l = static_cast<int>(rng() % static_cast<unsigned>(n));
            r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            const auto first = a.begin() + l;
            const auto last = a.begin() + r;
            long long sum = 0;
            for (auto it = first; it != last; ++it) sum += *it;
            const auto summary = t.query(l, r);
            REQUIRE(summary.sum == sum);
            REQUIRE(summary.min == *std::min_element(first, last));
            REQUIRE(summary.max == *std::max_element(first, last));
        }
    }
}
