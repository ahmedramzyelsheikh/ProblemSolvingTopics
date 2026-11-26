#include <doctest/doctest.h>

#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

#include "graph_algorithms/functional_graph.hpp"

using namespace ps::graph_algorithms;

TEST_CASE("functional graph cycles, tails and step counts") {
    const FunctionalGraph g({1, 2, 0, 2, 3, 5});
    CHECK(g.cycle_count() == 2);
    CHECK(g.cycle_length(4) == 3);
    CHECK(g.distance_to_cycle(4) == 2);
    CHECK(g.cycle_entry(4) == 2);
    CHECK(g.on_cycle(5));
    CHECK(g.steps(4, 1) == 4);
    CHECK(g.steps(4, 3) == 1);
    CHECK_FALSE(g.steps(3, 4).has_value());
    CHECK_FALSE(g.steps(0, 5).has_value());
    CHECK_THROWS_AS(FunctionalGraph({3}), std::out_of_range);
    std::mt19937_64 rng(616);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 15);
        std::vector<int> next(static_cast<std::size_t>(n));
        for (auto& x : next) x = static_cast<int>(rng() % static_cast<unsigned>(n));
        const FunctionalGraph f(next);
        for (int u = 0; u < n; ++u) {
            std::vector<int> first(static_cast<std::size_t>(n), -1);
            int v = u;
            for (int step = 0; step <= 2 * n; ++step) {
                if (first[static_cast<std::size_t>(v)] == -1) first[static_cast<std::size_t>(v)] = step;
                v = next[static_cast<std::size_t>(v)];
            }
            int tail = 0;
            for (int x = u; first[static_cast<std::size_t>(x)] != -1; x = next[static_cast<std::size_t>(x)]) {
                int y = next[static_cast<std::size_t>(x)];
                bool returns = false;
                for (int s = 0; s < n; ++s, y = next[static_cast<std::size_t>(y)])
                    if (y == x) returns = true;
                if (returns) break;
                ++tail;
            }
            REQUIRE(f.distance_to_cycle(u) == tail);
            REQUIRE(f.on_cycle(u) == (tail == 0));
            for (int t = 0; t < n; ++t) {
                const int expected = first[static_cast<std::size_t>(t)];
                const auto got = f.steps(u, t);
                REQUIRE(got.has_value() == (expected != -1));
                if (got) REQUIRE(*got == expected);
            }
        }
    }
}
