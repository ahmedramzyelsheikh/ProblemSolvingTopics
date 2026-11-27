#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "range_queries/wavelet_matrix.hpp"

using namespace ps::range_queries;

TEST_CASE("wavelet matrix access, rank, k-th and range counts") {
    const WaveletMatrix wm({5, 1, 4, 1, 9, 2, 6, 1});
    CHECK(wm.access(4) == 9);
    CHECK(wm.rank(1, 8) == 3);
    CHECK(wm.kth_smallest(0, 8, 3) == 2);
    CHECK(wm.count_less(2, 7, 5) == 3);
    CHECK(wm.count_in(0, 8, 2, 7) == 4);
    CHECK_THROWS_AS(WaveletMatrix({1, -2}), std::invalid_argument);
    std::mt19937_64 rng(730);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        std::vector<long long> a(static_cast<std::size_t>(n));
        const long long bound = 1 + static_cast<long long>(rng() % 1000);
        for (auto& x : a) x = static_cast<long long>(rng() % static_cast<unsigned long long>(bound));
        const WaveletMatrix w(a);
        for (int i = 0; i < n; ++i) REQUIRE(w.access(i) == a[static_cast<std::size_t>(i)]);
        for (int q = 0; q < 100; ++q) {
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            std::vector<long long> part(a.begin() + l, a.begin() + r);
            std::sort(part.begin(), part.end());
            const int k = static_cast<int>(rng() % part.size());
            REQUIRE(w.kth_smallest(l, r, k) == part[static_cast<std::size_t>(k)]);
            const long long x = static_cast<long long>(rng() % static_cast<unsigned long long>(bound + 5));
            REQUIRE(w.count_less(l, r, x) == std::lower_bound(part.begin(), part.end(), x) - part.begin());
            const long long y = static_cast<long long>(rng() % static_cast<unsigned long long>(bound + 5));
            REQUIRE(w.rank(y, r) == std::count(a.begin(), a.begin() + r, y));
        }
    }
}
