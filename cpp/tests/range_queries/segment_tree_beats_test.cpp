#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "range_queries/segment_tree_beats.hpp"

using namespace ps::range_queries;

TEST_CASE("segment tree beats with chmin, chmax and add") {
    SegmentTreeBeats tree({5, 1, 7, 3, 9});
    tree.chmin(0, 5, 6);
    CHECK(tree.sum(0, 5) == 5 + 1 + 6 + 3 + 6);
    tree.chmax(1, 4, 4);
    CHECK(tree.sum(0, 5) == 5 + 4 + 6 + 4 + 6);
    tree.add(0, 2, -10);
    CHECK(tree.min(0, 5) == -6);
    CHECK(tree.max(0, 5) == 6);
    std::mt19937_64 rng(728);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 50);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 41) - 20;
        SegmentTreeBeats t(a);
        for (int step = 0; step < 200; ++step) {
            int l = static_cast<int>(rng() % static_cast<unsigned>(n));
            int r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            const long long x = static_cast<long long>(rng() % 41) - 20;
            switch (rng() % 3) {
                case 0:
                    t.chmin(l, r, x);
                    for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] = std::min(a[static_cast<std::size_t>(k)], x);
                    break;
                case 1:
                    t.chmax(l, r, x);
                    for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] = std::max(a[static_cast<std::size_t>(k)], x);
                    break;
                default:
                    t.add(l, r, x / 4);
                    for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] += x / 4;
            }
            l = static_cast<int>(rng() % static_cast<unsigned>(n));
            r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            long long s = 0;
            for (int k = l; k < r; ++k) s += a[static_cast<std::size_t>(k)];
            REQUIRE(t.sum(l, r) == s);
            REQUIRE(t.max(l, r) == *std::max_element(a.begin() + l, a.begin() + r));
            REQUIRE(t.min(l, r) == *std::min_element(a.begin() + l, a.begin() + r));
        }
    }
}
