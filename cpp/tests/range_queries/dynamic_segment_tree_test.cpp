#include <doctest/doctest.h>

#include <map>
#include <random>
#include <stdexcept>

#include "range_queries/dynamic_segment_tree.hpp"

using namespace ps::range_queries;

TEST_CASE("dynamic segment tree over a huge coordinate range") {
    DynamicSegmentTree tree(-1'000'000'000'000LL, 1'000'000'000'000LL);
    tree.add(-5, 3);
    tree.add(999'999'999'999LL, 4);
    tree.add(0, 2);
    CHECK(tree.query(-10, 1) == 5);
    CHECK(tree.query(0, 1'000'000'000'000LL) == 6);
    CHECK(tree.lower_bound(4) == 0);
    CHECK(tree.lower_bound(6) == 999'999'999'999LL);
    CHECK(tree.lower_bound(10) == 1'000'000'000'000LL);
    CHECK(tree.node_count() < 3 * 45);
    CHECK_THROWS_AS(tree.add(1'000'000'000'000LL, 1), std::out_of_range);
    std::mt19937_64 rng(725);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const long long low = -static_cast<long long>(rng() % 1000);
        const long long high = low + 1 + static_cast<long long>(rng() % 2000);
        DynamicSegmentTree t(low, high);
        std::map<long long, long long> reference;
        for (int step = 0; step < 300; ++step) {
            const long long p = low + static_cast<long long>(rng() % static_cast<unsigned long long>(high - low));
            const long long d = static_cast<long long>(rng() % 5);
            t.add(p, d);
            reference[p] += d;
            const long long a = low + static_cast<long long>(rng() % static_cast<unsigned long long>(high - low + 1));
            const long long b = a + static_cast<long long>(rng() % static_cast<unsigned long long>(high - a + 1));
            long long s = 0;
            for (const auto& [key, value] : reference)
                if (a <= key && key < b) s += value;
            REQUIRE(t.query(a, b) == s);
            const long long target = static_cast<long long>(rng() % 60);
            long long running = 0;
            long long expected = high;
            if (target <= 0) {
                expected = low;
            } else {
                for (const auto& [key, value] : reference) {
                    running += value;
                    if (running >= target) {
                        expected = key;
                        break;
                    }
                }
            }
            REQUIRE(t.lower_bound(target) == expected);
        }
    }
}
