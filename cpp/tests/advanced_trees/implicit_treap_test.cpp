#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "advanced_trees/implicit_treap.hpp"

using namespace ps::advanced_trees;

TEST_CASE("implicit treap supports sequence edits, reversals and range sums") {
    ImplicitTreap small;
    for (int i = 0; i < 5; ++i) small.insert(i, i + 1);
    small.reverse(1, 4);
    CHECK(small.to_vector() == std::vector<long long>{1, 4, 3, 2, 5});
    small.add(0, 2, 10);
    CHECK(small.sum(0, 5) == 35);
    small.erase(2);
    CHECK(small.to_vector() == std::vector<long long>{11, 14, 2, 5});
    CHECK_THROWS_AS(small.sum(3, 3), std::out_of_range);
    std::mt19937_64 rng(814);
    for (int iteration = 0; iteration < 60; ++iteration) {
        ImplicitTreap treap(rng());
        std::vector<long long> plain;
        for (int step = 0; step < 300; ++step) {
            const int op = static_cast<int>(rng() % 6);
            const int n = static_cast<int>(plain.size());
            if (op == 0 || n == 0) {
                const int pos = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
                const long long value = static_cast<long long>(rng() % 100) - 50;
                treap.insert(pos, value);
                plain.insert(plain.begin() + pos, value);
                continue;
            }
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            if (op == 1) {
                treap.erase(l);
                plain.erase(plain.begin() + l);
            } else if (op == 2) {
                treap.reverse(l, r);
                std::reverse(plain.begin() + l, plain.begin() + r);
            } else if (op == 3) {
                const long long d = static_cast<long long>(rng() % 21) - 10;
                treap.add(l, r, d);
                for (int i = l; i < r; ++i) plain[i] += d;
            } else if (op == 4) {
                REQUIRE(treap.sum(l, r) == std::accumulate(plain.begin() + l, plain.begin() + r, 0LL));
            } else {
                REQUIRE(treap.get(l) == plain[l]);
            }
            REQUIRE(treap.size() == static_cast<int>(plain.size()));
        }
        REQUIRE(treap.to_vector() == plain);
    }
}
