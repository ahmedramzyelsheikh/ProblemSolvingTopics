#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "trees/dsu.hpp"

using namespace ps::trees;

TEST_CASE("disjoint set union matches a labelling brute force") {
    DisjointSetUnion dsu(5);
    CHECK(dsu.components() == 5);
    CHECK(dsu.unite(0, 1));
    CHECK(dsu.unite(3, 4));
    CHECK_FALSE(dsu.unite(1, 0));
    CHECK(dsu.same(3, 4));
    CHECK_FALSE(dsu.same(0, 3));
    CHECK(dsu.size(1) == 2);
    CHECK(dsu.components() == 3);
    std::mt19937_64 rng(441);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        DisjointSetUnion d(n);
        std::vector<int> label(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) label[static_cast<std::size_t>(i)] = i;
        for (int step = 0; step < 200; ++step) {
            const int a = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int b = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int la = label[static_cast<std::size_t>(a)];
            const int lb = label[static_cast<std::size_t>(b)];
            if (rng() % 2) {
                REQUIRE(d.unite(a, b) == (la != lb));
                for (auto& l : label)
                    if (l == lb) l = la;
            } else {
                REQUIRE(d.same(a, b) == (la == lb));
                int size = 0;
                for (int l : label) size += l == la ? 1 : 0;
                REQUIRE(d.size(a) == size);
            }
        }
        std::vector<bool> seen(static_cast<std::size_t>(n), false);
        int components = 0;
        for (int l : label) {
            if (!seen[static_cast<std::size_t>(l)]) ++components;
            seen[static_cast<std::size_t>(l)] = true;
        }
        REQUIRE(d.components() == components);
    }
    DisjointSetUnion chain(1'000'000);
    for (int i = 1; i < 1'000'000; ++i) chain.unite(i - 1, i);
    CHECK(chain.size(0) == 1'000'000);
    CHECK(chain.components() == 1);
}
