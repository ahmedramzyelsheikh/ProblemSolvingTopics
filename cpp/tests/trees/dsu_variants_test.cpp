#include <doctest/doctest.h>

#include <optional>
#include <random>
#include <vector>

#include "trees/dsu_variants.hpp"

using namespace ps::trees;

TEST_CASE("rollback DSU restores earlier states") {
    RollbackDsu dsu(4);
    const auto empty = dsu.snapshot();
    CHECK(dsu.unite(0, 1));
    const auto after_first = dsu.snapshot();
    CHECK(dsu.unite(2, 3));
    CHECK_FALSE(dsu.unite(1, 0));
    CHECK(dsu.unite(1, 2));
    CHECK(dsu.components() == 1);
    dsu.rollback(after_first);
    CHECK(dsu.components() == 3);
    CHECK(dsu.same(0, 1));
    CHECK_FALSE(dsu.same(2, 3));
    dsu.rollback(empty);
    CHECK(dsu.components() == 4);
    std::mt19937_64 rng(451);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 20);
        RollbackDsu d(n);
        std::vector<std::vector<int>> labels{std::vector<int>(static_cast<std::size_t>(n))};
        for (int i = 0; i < n; ++i) labels[0][static_cast<std::size_t>(i)] = i;
        std::vector<std::size_t> snapshots{d.snapshot()};
        for (int step = 0; step < 100; ++step) {
            const auto op = rng() % 5;
            if (op == 0 && snapshots.size() > 1) {
                const auto target = snapshots.back();
                snapshots.pop_back();
                labels.pop_back();
                d.rollback(target);
            } else if (op == 1) {
                snapshots.push_back(d.snapshot());
                labels.push_back(labels.back());
            } else {
                const int a = static_cast<int>(rng() % static_cast<unsigned>(n));
                const int b = static_cast<int>(rng() % static_cast<unsigned>(n));
                auto& label = labels.back();
                const int la = label[static_cast<std::size_t>(a)];
                const int lb = label[static_cast<std::size_t>(b)];
                REQUIRE(d.unite(a, b) == (la != lb));
                for (auto& l : label)
                    if (l == lb) l = la;
            }
            const auto& label = labels.back();
            for (int a = 0; a < n; ++a)
                for (int b = 0; b < n; ++b) REQUIRE(d.same(a, b) == (label[static_cast<std::size_t>(a)] == label[static_cast<std::size_t>(b)]));
        }
    }
}

TEST_CASE("weighted DSU keeps value differences consistent") {
    WeightedDsu dsu(4);
    CHECK(dsu.unite(0, 1, 5));
    CHECK(dsu.unite(1, 2, -2));
    CHECK(dsu.difference(0, 2) == 3);
    CHECK(dsu.difference(2, 0) == -3);
    CHECK_FALSE(dsu.difference(0, 3).has_value());
    CHECK(dsu.unite(0, 2, 3));
    CHECK_FALSE(dsu.unite(0, 2, 4));
    std::mt19937_64 rng(452);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        std::vector<long long> hidden(static_cast<std::size_t>(n));
        for (auto& x : hidden) x = static_cast<long long>(rng() % 100);
        WeightedDsu d(n);
        for (int step = 0; step < 60; ++step) {
            const int a = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int b = static_cast<int>(rng() % static_cast<unsigned>(n));
            const long long truth = hidden[static_cast<std::size_t>(b)] - hidden[static_cast<std::size_t>(a)];
            const auto known = d.difference(a, b);
            if (known) REQUIRE(*known == truth);
            const bool lie = rng() % 4 == 0;
            const bool accepted = d.unite(a, b, lie ? truth + 1 : truth);
            REQUIRE(accepted == (!lie || !known.has_value()));
            if (lie && !known) {
                d = WeightedDsu(n);
            }
        }
    }
}

TEST_CASE("parity DSU detects odd cycles") {
    ParityDsu dsu(3);
    CHECK(dsu.unite(0, 1, true));
    CHECK(dsu.unite(1, 2, true));
    CHECK(dsu.different(0, 2) == false);
    CHECK_FALSE(dsu.unite(0, 2, true));
    CHECK(dsu.unite(0, 2, false));
    std::mt19937_64 rng(453);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 2 + static_cast<int>(rng() % 20);
        std::vector<int> colour(static_cast<std::size_t>(n));
        for (auto& c : colour) c = static_cast<int>(rng() % 2);
        ParityDsu d(n);
        for (int step = 0; step < 60; ++step) {
            const int a = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int b = static_cast<int>(rng() % static_cast<unsigned>(n));
            const bool truth = colour[static_cast<std::size_t>(a)] != colour[static_cast<std::size_t>(b)];
            const auto known = d.different(a, b);
            if (known) REQUIRE(*known == truth);
            REQUIRE(d.unite(a, b, truth));
            if (known) REQUIRE_FALSE(d.unite(a, b, !truth));
        }
    }
}
