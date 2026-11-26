#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <tuple>
#include <vector>

#include "graph_algorithms/two_sat.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("2-SAT finds a satisfying assignment exactly when one exists") {
    TwoSat simple(2);
    simple.add_clause(0, true, 1, true);
    simple.force(0, false);
    CHECK(simple.solve() == std::vector<bool>{false, true});
    TwoSat impossible(1);
    impossible.force(0, true);
    impossible.force(0, false);
    CHECK_FALSE(impossible.solve().has_value());
    TwoSat relations(3);
    relations.add_equal(0, 1);
    relations.add_different(1, 2);
    relations.force(2, true);
    CHECK(relations.solve() == std::vector<bool>{false, false, true});
    CHECK_THROWS_AS(relations.force(3, true), std::out_of_range);
    std::mt19937_64 rng(612);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 8);
        const int m = static_cast<int>(rng() % 20);
        std::vector<std::tuple<int, bool, int, bool>> clauses;
        TwoSat sat(n);
        for (int i = 0; i < m; ++i) {
            const int a = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int b = static_cast<int>(rng() % static_cast<unsigned>(n));
            const bool va = rng() % 2;
            const bool vb = rng() % 2;
            clauses.push_back({a, va, b, vb});
            sat.add_clause(a, va, b, vb);
        }
        const auto satisfied = [&](const std::vector<bool>& x) {
            for (const auto& [a, va, b, vb] : clauses)
                if (x[static_cast<std::size_t>(a)] != va && x[static_cast<std::size_t>(b)] != vb) return false;
            return true;
        };
        bool exists = false;
        for (int mask = 0; mask < (1 << n) && !exists; ++mask) {
            std::vector<bool> x(static_cast<std::size_t>(n));
            for (int i = 0; i < n; ++i) x[static_cast<std::size_t>(i)] = mask >> i & 1;
            exists = satisfied(x);
        }
        const auto answer = sat.solve();
        REQUIRE(answer.has_value() == exists);
        if (answer) REQUIRE(satisfied(*answer));
    }
}
