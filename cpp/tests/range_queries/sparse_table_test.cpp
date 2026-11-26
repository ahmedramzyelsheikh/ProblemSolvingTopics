#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "range_queries/sparse_table.hpp"

using namespace ps::range_queries;

TEST_CASE("sparse table answers idempotent range queries") {
    const std::vector<long long> values{5, 2, 8, 1, 9, 3};
    const auto min_op = [](long long a, long long b) { return std::min(a, b); };
    const SparseTable<long long, decltype(min_op)> table(values, min_op);
    CHECK(table.query(0, 6) == 1);
    CHECK(table.query(4, 6) == 3);
    CHECK(table.query(2, 3) == 8);
    CHECK_THROWS_AS(table.query(3, 3), std::out_of_range);
    std::mt19937_64 rng(701);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 70);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 1000);
        const auto gcd_op = [](long long x, long long y) { return std::gcd(x, y); };
        const auto max_op = [](long long x, long long y) { return std::max(x, y); };
        const SparseTable<long long, decltype(gcd_op)> gcds(a, gcd_op);
        const SparseTable<long long, decltype(max_op)> maxes(a, max_op);
        for (int l = 0; l < n; ++l) {
            long long g = 0;
            long long m = a[static_cast<std::size_t>(l)];
            for (int r = l + 1; r <= n; ++r) {
                g = std::gcd(g, a[static_cast<std::size_t>(r - 1)]);
                m = std::max(m, a[static_cast<std::size_t>(r - 1)]);
                REQUIRE(gcds.query(l, r) == g);
                REQUIRE(maxes.query(l, r) == m);
            }
        }
    }
}

TEST_CASE("disjoint sparse table answers any associative operation") {
    std::mt19937_64 rng(702);
    const long long mod = 1'000'000'007;
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 70);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 1000);
        const auto sum_op = std::plus<long long>();
        const auto product_op = [mod](long long x, long long y) { return x * y % mod; };
        const DisjointSparseTable<long long, decltype(sum_op)> sums(a, sum_op);
        const DisjointSparseTable<long long, decltype(product_op)> products(a, product_op);
        for (int l = 0; l < n; ++l) {
            long long s = 0;
            long long p = 1;
            for (int r = l + 1; r <= n; ++r) {
                s += a[static_cast<std::size_t>(r - 1)];
                p = p * a[static_cast<std::size_t>(r - 1)] % mod;
                REQUIRE(sums.query(l, r) == s);
                REQUIRE(products.query(l, r) == p);
            }
        }
    }
}
