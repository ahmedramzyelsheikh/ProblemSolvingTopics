#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "range_queries/persistent_segment_tree.hpp"

using namespace ps::range_queries;

TEST_CASE("persistent segment tree keeps every version") {
    PersistentSegmentTree tree(4);
    const int v0 = tree.build({1, 2, 3, 4});
    const int v1 = tree.set(v0, 1, 10);
    const int v2 = tree.add(v1, 3, 5);
    CHECK(tree.query(v0, 0, 4) == 10);
    CHECK(tree.query(v1, 0, 4) == 18);
    CHECK(tree.query(v2, 2, 4) == 12);
    CHECK(tree.query(v0, 1, 2) == 2);
    std::mt19937_64 rng(723);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        PersistentSegmentTree t(n);
        std::vector<std::vector<long long>> arrays;
        std::vector<int> roots;
        std::vector<long long> initial(static_cast<std::size_t>(n));
        for (auto& x : initial) x = static_cast<long long>(rng() % 10);
        arrays.push_back(initial);
        roots.push_back(t.build(initial));
        for (int step = 0; step < 100; ++step) {
            const auto base = rng() % roots.size();
            auto copy = arrays[base];
            const int i = static_cast<int>(rng() % static_cast<unsigned>(n));
            const long long value = static_cast<long long>(rng() % 10);
            copy[static_cast<std::size_t>(i)] = value;
            roots.push_back(t.set(roots[base], i, value));
            arrays.push_back(copy);
            const auto check = rng() % roots.size();
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            const int r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
            long long s = 0;
            for (int k = l; k < r; ++k) s += arrays[check][static_cast<std::size_t>(k)];
            REQUIRE(t.query(roots[check], l, r) == s);
        }
    }
}

TEST_CASE("k-th smallest in a range with a persistent tree") {
    const RangeKthSmallest small({5, 1, 4, 1, 9, 2});
    CHECK(small.kth(0, 6, 0) == 1);
    CHECK(small.kth(1, 5, 2) == 4);
    CHECK(small.count_less(0, 6, 4) == 3);
    CHECK_THROWS_AS(small.kth(2, 3, 1), std::out_of_range);
    std::mt19937_64 rng(724);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 50);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 30) - 10;
        const RangeKthSmallest r(a);
        for (int q = 0; q < 100; ++q) {
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int rr = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            std::vector<long long> part(a.begin() + l, a.begin() + rr);
            std::sort(part.begin(), part.end());
            const int k = static_cast<int>(rng() % part.size());
            REQUIRE(r.kth(l, rr, k) == part[static_cast<std::size_t>(k)]);
            const long long x = static_cast<long long>(rng() % 40) - 15;
            REQUIRE(r.count_less(l, rr, x) == std::lower_bound(part.begin(), part.end(), x) - part.begin());
        }
    }
}
