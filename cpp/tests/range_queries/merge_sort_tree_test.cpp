#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "range_queries/merge_sort_tree.hpp"

using namespace ps::range_queries;

TEST_CASE("merge sort tree counts and k-th elements") {
    const MergeSortTree tree({5, 1, 4, 1, 9, 2});
    CHECK(tree.count_less(0, 6, 4) == 3);
    CHECK(tree.count_in(1, 5, 1, 5) == 3);
    CHECK(tree.kth(1, 5, 2) == 4);
    CHECK_THROWS_AS(tree.kth(0, 2, 2), std::out_of_range);
    std::mt19937_64 rng(729);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 50);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 30) - 10;
        const MergeSortTree t(a);
        for (int q = 0; q < 100; ++q) {
            const int l = static_cast<int>(rng() % static_cast<unsigned>(n));
            const int r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            std::vector<long long> part(a.begin() + l, a.begin() + r);
            std::sort(part.begin(), part.end());
            const long long x = static_cast<long long>(rng() % 40) - 15;
            REQUIRE(t.count_less(l, r, x) == std::lower_bound(part.begin(), part.end(), x) - part.begin());
            const int k = static_cast<int>(rng() % part.size());
            REQUIRE(t.kth(l, r, k) == part[static_cast<std::size_t>(k)]);
        }
    }
}
