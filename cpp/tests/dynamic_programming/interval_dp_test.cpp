#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <functional>
#include <numeric>
#include <random>
#include <vector>

#include "dynamic_programming/interval_dp.hpp"

using namespace ps::dp;

TEST_CASE("interval DP: matrix chains, merging piles and the removal game") {
    const auto chain = matrix_chain({10, 30, 5, 60});
    CHECK(chain.cost == 4500);
    CHECK(chain.order == "((A1A2)A3)");
    CHECK(merge_piles({4, 1, 1, 4}) == 18);
    CHECK(removal_game({4, 5, 1, 3}) == 8);
    std::mt19937_64 rng(906);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 7);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = 1 + static_cast<long long>(rng() % 9);
        std::function<long long(std::vector<long long>)> merge_brute = [&](std::vector<long long> piles) -> long long {
            if (piles.size() <= 1) return 0;
            long long best = LLONG_MAX;
            for (std::size_t i = 0; i + 1 < piles.size(); ++i) {
                auto next = piles;
                next[i] += next[i + 1];
                next.erase(next.begin() + static_cast<long long>(i) + 1);
                best = std::min(best, piles[i] + piles[i + 1] + merge_brute(next));
            }
            return best;
        };
        REQUIRE(merge_piles(a) == merge_brute(a));
        std::function<long long(int, int)> diff = [&](int l, int r) -> long long {
            if (l > r) return 0;
            return std::max(a[l] - diff(l + 1, r), a[r] - diff(l, r - 1));
        };
        const long long total = std::accumulate(a.begin(), a.end(), 0LL);
        REQUIRE(removal_game(a) == (total + diff(0, n - 1)) / 2);
        std::vector<long long> dims(static_cast<std::size_t>(n) + 1);
        for (auto& d : dims) d = 1 + static_cast<long long>(rng() % 9);
        std::function<long long(int, int)> chain_brute = [&](int i, int j) -> long long {
            if (i == j) return 0;
            long long best = LLONG_MAX;
            for (int k = i; k < j; ++k) best = std::min(best, chain_brute(i, k) + chain_brute(k + 1, j) + dims[i] * dims[k + 1] * dims[j + 1]);
            return best;
        };
        const auto got = matrix_chain(dims);
        REQUIRE(got.cost == chain_brute(0, n - 1));
        REQUIRE(std::count(got.order.begin(), got.order.end(), 'A') == n);
    }
}
