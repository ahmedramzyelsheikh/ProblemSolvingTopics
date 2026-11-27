#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "dynamic_programming/divide_and_conquer_dp.hpp"

using namespace ps::dp;

TEST_CASE("divide and conquer optimisation matches the quadratic DP") {
    CHECK(min_sum_of_squared_groups({2, 3, 1, 2, 2, 3, 4, 1}, 3) == 110);
    CHECK(min_sum_of_squared_groups({2, 3, 1, 2, 2, 3, 4, 1}, 2) == 164);
    CHECK(min_sum_of_squared_groups({2, 3, 1, 2, 2, 3}, 3) == 59);
    std::mt19937_64 rng(1104);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 30);
        const int groups = 1 + static_cast<int>(rng() % static_cast<unsigned>(n));
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = 1 + static_cast<long long>(rng() % 20);
        std::vector<long long> prefix(static_cast<std::size_t>(n) + 1, 0);
        for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];
        std::vector<std::vector<long long>> best(static_cast<std::size_t>(groups) + 1, std::vector<long long>(static_cast<std::size_t>(n) + 1, LLONG_MAX));
        best[0][0] = 0;
        for (int g = 1; g <= groups; ++g) {
            for (int j = 1; j <= n; ++j) {
                for (int i = 0; i < j; ++i) {
                    if (best[g - 1][i] == LLONG_MAX) continue;
                    const long long s = prefix[j] - prefix[i];
                    best[g][j] = std::min(best[g][j], best[g - 1][i] + s * s);
                }
            }
        }
        REQUIRE(min_sum_of_squared_groups(a, groups) == best[groups][n]);
    }
}
