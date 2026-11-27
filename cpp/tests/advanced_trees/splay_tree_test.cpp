#include <doctest/doctest.h>

#include <iterator>
#include <random>
#include <set>
#include <stdexcept>

#include "advanced_trees/splay_tree.hpp"

using namespace ps::advanced_trees;

TEST_CASE("splay tree behaves like an ordered set with ranks") {
    SplayTree small;
    for (long long key : {5, 1, 9, 3, 7}) CHECK(small.insert(key));
    CHECK_FALSE(small.insert(3));
    CHECK(small.kth(2) == 5);
    CHECK(small.count_less(8) == 4);
    CHECK(small.lower_bound(6) == 7);
    CHECK_FALSE(small.lower_bound(10).has_value());
    CHECK(small.erase(5));
    CHECK_FALSE(small.contains(5));
    CHECK_THROWS_AS(small.kth(4), std::out_of_range);
    std::mt19937_64 rng(815);
    for (int iteration = 0; iteration < 60; ++iteration) {
        SplayTree tree;
        std::set<long long> plain;
        const long long range = 1 + static_cast<long long>(rng() % 200);
        for (int step = 0; step < 500; ++step) {
            const long long key = static_cast<long long>(rng() % static_cast<unsigned long long>(range)) - range / 2;
            switch (rng() % 6) {
                case 0:
                case 1:
                    REQUIRE(tree.insert(key) == plain.insert(key).second);
                    break;
                case 2:
                    REQUIRE(tree.erase(key) == (plain.erase(key) == 1));
                    break;
                case 3:
                    REQUIRE(tree.contains(key) == (plain.count(key) == 1));
                    break;
                case 4: {
                    REQUIRE(tree.count_less(key) == std::distance(plain.begin(), plain.lower_bound(key)));
                    const auto it = plain.lower_bound(key);
                    const auto got = tree.lower_bound(key);
                    REQUIRE(got.has_value() == (it != plain.end()));
                    if (got) REQUIRE(*got == *it);
                    break;
                }
                default:
                    if (!plain.empty()) {
                        const int k = static_cast<int>(rng() % plain.size());
                        REQUIRE(tree.kth(k) == *std::next(plain.begin(), k));
                    }
            }
            REQUIRE(tree.size() == static_cast<int>(plain.size()));
        }
    }
    SplayTree sorted;
    for (long long key = 0; key < 100000; ++key) sorted.insert(key);
    for (long long key = 0; key < 100000; key += 7) REQUIRE(sorted.contains(key));
}
