#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "dynamic_programming/interval_dp.hpp"
#include "dynamic_programming/knuth_optimization.hpp"

using namespace ps::dp;

TEST_CASE("Knuth optimisation matches the cubic interval DP") {
    CHECK(merge_piles_knuth({4, 1, 1, 4}) == 18);
    CHECK(min_cut_cost(7, {1, 3, 4, 5}) == 16);
    CHECK(min_cut_cost(9, {5, 6, 1, 4, 2}) == 22);
    std::mt19937_64 rng(1105);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 25);
        std::vector<long long> piles(static_cast<std::size_t>(n));
        for (auto& x : piles) x = 1 + static_cast<long long>(rng() % 30);
        REQUIRE(merge_piles_knuth(piles) == merge_piles(piles));
        const long long length = 2 + static_cast<long long>(rng() % 40);
        std::vector<long long> cuts;
        const int count = static_cast<int>(rng() % 10);
        for (int i = 0; i < count; ++i) cuts.push_back(1 + static_cast<long long>(rng() % static_cast<unsigned long long>(length - 1)));
        std::vector<long long> points{0};
        auto sorted = cuts;
        std::sort(sorted.begin(), sorted.end());
        sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
        points.insert(points.end(), sorted.begin(), sorted.end());
        points.push_back(length);
        const int m = static_cast<int>(points.size());
        std::vector<std::vector<long long>> cost(static_cast<std::size_t>(m), std::vector<long long>(static_cast<std::size_t>(m), 0));
        for (int gap = 2; gap < m; ++gap) {
            for (int i = 0; i + gap < m; ++i) {
                const int j = i + gap;
                long long best = LLONG_MAX;
                for (int k = i + 1; k < j; ++k) best = std::min(best, cost[i][k] + cost[k][j]);
                cost[i][j] = best + points[j] - points[i];
            }
        }
        REQUIRE(min_cut_cost(length, cuts) == cost[0][m - 1]);
    }
}
