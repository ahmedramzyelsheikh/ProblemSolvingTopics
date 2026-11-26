#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "range_queries/sqrt_decomposition.hpp"

using namespace ps::range_queries;

TEST_CASE("sqrt decomposition with range add, sum and min") {
    SqrtDecomposition blocks(std::vector<long long>{4, 1, 7, 3, 8, 2, 6, 5, 9}, 3);
    CHECK(blocks.block_size() == 3);
    blocks.range_add(2, 7, 10);
    CHECK(blocks.range_sum(0, 9) == 45 + 50);
    CHECK(blocks.range_min(2, 9) == 5);
    std::mt19937_64 rng(708);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 60);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 21) - 10;
        SqrtDecomposition s(a, 1 + static_cast<int>(rng() % 9));
        for (int step = 0; step < 200; ++step) {
            int l = static_cast<int>(rng() % static_cast<unsigned>(n + 1));
            int r = l + static_cast<int>(rng() % static_cast<unsigned>(n - l + 1));
            const long long d = static_cast<long long>(rng() % 21) - 10;
            s.range_add(l, r, d);
            for (int k = l; k < r; ++k) a[static_cast<std::size_t>(k)] += d;
            l = static_cast<int>(rng() % static_cast<unsigned>(n));
            r = l + 1 + static_cast<int>(rng() % static_cast<unsigned>(n - l));
            long long sum = 0;
            for (int k = l; k < r; ++k) sum += a[static_cast<std::size_t>(k)];
            REQUIRE(s.range_sum(l, r) == sum);
            REQUIRE(s.range_min(l, r) == *std::min_element(a.begin() + l, a.begin() + r));
        }
    }
}
