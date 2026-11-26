#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <limits>
#include <random>
#include <vector>

#include "range_queries/segment_tree.hpp"

using namespace ps::range_queries;

TEST_CASE("segment tree point updates, range queries and max_right") {
    const auto sum_op = std::plus<long long>();
    SegmentTree<long long, decltype(sum_op)> sums(std::vector<long long>{5, 3, 7, 1}, 0, sum_op);
    CHECK(sums.query(0, 4) == 16);
    sums.set(2, 0);
    CHECK(sums.query(1, 3) == 3);
    CHECK(sums.max_right(0, [](long long s) { return s <= 8; }) == 3);
    std::mt19937_64 rng(706);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 20);
        const auto min_op = [](long long x, long long y) { return std::min(x, y); };
        SegmentTree<long long, decltype(min_op)> mins(a, std::numeric_limits<long long>::max(), min_op);
        SegmentTree<long long, decltype(sum_op)> s(a, 0, sum_op);
        for (int step = 0; step < 200; ++step) {
            const int i = static_cast<int>(rng() % static_cast<unsigned>(n));
            const long long v = static_cast<long long>(rng() % 20);
            mins.set(i, v);
            s.set(i, v);
            a[static_cast<std::size_t>(i)] = v;
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            const int r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
            long long total = 0;
            long long best = std::numeric_limits<long long>::max();
            for (int k = l; k < r; ++k) {
                total += a[static_cast<std::size_t>(k)];
                best = std::min(best, a[static_cast<std::size_t>(k)]);
            }
            REQUIRE(s.query(l, r) == total);
            REQUIRE(mins.query(l, r) == best);
            REQUIRE(s.get(i) == v);
            const long long limit = static_cast<long long>(rng() % 100);
            int expected = l;
            long long running = 0;
            while (expected < n && running + a[static_cast<std::size_t>(expected)] <= limit) running += a[static_cast<std::size_t>(expected++)];
            REQUIRE(s.max_right(l, [limit](long long x) { return x <= limit; }) == expected);
        }
    }
}
