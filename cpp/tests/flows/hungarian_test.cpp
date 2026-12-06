#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <set>
#include <vector>

#include "flows/hungarian.hpp"
#include "flows/min_cost_flow.hpp"

using namespace ps::flows;

namespace {

long long brute(const std::vector<std::vector<long long>>& cost, std::size_t row, unsigned used) {
    if (row == cost.size()) return 0;
    long long best = LLONG_MAX;
    for (std::size_t j = 0; j < cost[row].size(); ++j) {
        if (used >> j & 1) continue;
        best = std::min(best, cost[row][j] + brute(cost, row + 1, used | 1U << j));
    }
    return best;
}

std::vector<std::vector<long long>> random_matrix(std::mt19937_64& rng, int n, int m, long long low, long long high) {
    std::vector<std::vector<long long>> a(static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(m)));
    for (auto& row : a) {
        for (auto& x : row) x = low + static_cast<long long>(rng() % static_cast<unsigned long long>(high - low + 1));
    }
    return a;
}

}

TEST_CASE("Hungarian algorithm on a classic matrix") {
    const std::vector<std::vector<long long>> cost{{9, 2, 7, 8}, {6, 4, 3, 7}, {5, 8, 1, 8}, {7, 6, 9, 4}};
    const auto [total, assignment] = hungarian(cost);
    CHECK(total == 13);
    CHECK(assignment == std::vector<int>{1, 0, 2, 3});
    CHECK(max_weight_assignment({{1, 2}, {3, 4}}).first == 5);
}

TEST_CASE("Hungarian matches brute force on small rectangular matrices") {
    std::mt19937_64 rng(11501);
    for (int iteration = 0; iteration < 400; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 6);
        const int m = n + static_cast<int>(rng() % 3);
        const auto cost = random_matrix(rng, n, m, -20, 20);
        const auto [total, assignment] = hungarian(cost);
        REQUIRE(total == brute(cost, 0, 0));
        std::set<int> columns(assignment.begin(), assignment.end());
        REQUIRE(static_cast<int>(columns.size()) == n);
        long long recomputed = 0;
        for (int i = 0; i < n; ++i) recomputed += cost[i][assignment[i]];
        REQUIRE(recomputed == total);
    }
}

TEST_CASE("Hungarian agrees with min-cost flow on larger square matrices") {
    std::mt19937_64 rng(11502);
    for (int iteration = 0; iteration < 40; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        const auto cost = random_matrix(rng, n, n, 0, 1'000'000);
        REQUIRE(hungarian(cost).first == assignment_by_flow(cost));
    }
}
