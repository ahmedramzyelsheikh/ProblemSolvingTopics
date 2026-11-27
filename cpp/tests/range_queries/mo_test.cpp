#include <doctest/doctest.h>

#include <random>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

#include "range_queries/mo.hpp"

using namespace ps::range_queries;

namespace {

int distinct(const std::vector<int>& a, int l, int r) {
    return static_cast<int>(std::set<int>(a.begin() + l, a.begin() + r).size());
}

}

TEST_CASE("Mo's algorithm counts distinct values") {
    const std::vector<int> a{1, 2, 1, 3, 2, 2, 5};
    CHECK(distinct_in_ranges(a, {{0, 3}, {1, 6}, {6, 7}, {2, 2}}) == std::vector<int>{2, 3, 1, 0});
    CHECK_THROWS_AS(distinct_in_ranges(a, {{3, 8}}), std::out_of_range);
    std::mt19937_64 rng(721);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        std::vector<int> v(static_cast<std::size_t>(n));
        for (auto& x : v) x = static_cast<int>(rng() % 10) * 1000 - 3000;
        std::vector<std::pair<int, int>> queries;
        for (int q = 0; q < 80; ++q) {
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            queries.push_back({l, l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1))});
        }
        const auto got = distinct_in_ranges(v, queries);
        for (std::size_t q = 0; q < queries.size(); ++q) REQUIRE(got[q] == distinct(v, queries[q].first, queries[q].second));
    }
}

TEST_CASE("Mo's algorithm with updates") {
    std::mt19937_64 rng(722);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        std::vector<int> v(static_cast<std::size_t>(n));
        for (auto& x : v) x = static_cast<int>(rng() % 8);
        std::vector<MoOperation> operations;
        std::vector<int> expected;
        auto current = v;
        for (int step = 0; step < 100; ++step) {
            if (rng() % 3 == 0) {
                const int p = static_cast<int>(rng() % static_cast<unsigned>(n));
                const int value = static_cast<int>(rng() % 12);
                operations.push_back({true, p, value});
                current[static_cast<std::size_t>(p)] = value;
            } else {
                const int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
                const int r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
                operations.push_back({false, l, r});
                expected.push_back(distinct(current, l, r));
            }
        }
        REQUIRE(distinct_with_updates(v, operations) == expected);
    }
}
