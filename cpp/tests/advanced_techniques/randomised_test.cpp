#include <doctest/doctest.h>

#include <algorithm>
#include <cstdlib>
#include <map>
#include <random>
#include <vector>

#include "advanced_techniques/randomised.hpp"

using namespace ps::advanced_techniques;

TEST_CASE("quickselect matches sorting") {
    std::mt19937_64 rng(14401);
    for (int iteration = 0; iteration < 500; ++iteration) {
        std::vector<long long> a(1 + rng() % 50);
        for (auto& x : a) x = static_cast<long long>(rng() % 10);
        std::vector<long long> sorted = a;
        std::sort(sorted.begin(), sorted.end());
        const std::size_t k = rng() % a.size();
        REQUIRE(quickselect(a, k, rng) == sorted[k]);
    }
}

TEST_CASE("Freivalds accepts true products and rejects wrong ones") {
    std::mt19937_64 rng(14402);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const std::size_t n = 1 + rng() % 8;
        std::vector<std::vector<long long>> a(n, std::vector<long long>(n));
        std::vector<std::vector<long long>> b(n, std::vector<long long>(n));
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                a[i][j] = static_cast<long long>(rng() % 100);
                b[i][j] = static_cast<long long>(rng() % 100);
            }
        }
        std::vector<std::vector<long long>> c(n, std::vector<long long>(n, 0));
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                for (std::size_t t = 0; t < n; ++t) c[i][j] += a[i][t] * b[t][j];
            }
        }
        REQUIRE(freivalds(a, b, c, 20, rng));
        c[rng() % n][rng() % n] += 1 + static_cast<long long>(rng() % 5);
        REQUIRE_FALSE(freivalds(a, b, c, 40, rng));
    }
}

TEST_CASE("range multiset hashing and permutation checks") {
    std::mt19937_64 rng(14403);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<int> a(1 + rng() % 30);
        for (auto& x : a) x = 1 + static_cast<int>(rng() % 6);
        const RangeMultisetHash hash(a, rng);
        for (int query = 0; query < 50; ++query) {
            const std::size_t l1 = rng() % a.size();
            const std::size_t len = rng() % (a.size() - l1 + 1);
            const std::size_t l2 = rng() % (a.size() - len + 1);
            std::vector<int> x(a.begin() + static_cast<long>(l1), a.begin() + static_cast<long>(l1 + len));
            std::vector<int> y(a.begin() + static_cast<long>(l2), a.begin() + static_cast<long>(l2 + len));
            std::sort(x.begin(), x.end());
            std::sort(y.begin(), y.end());
            REQUIRE(hash.same_multiset(l1, l1 + len, l2, l2 + len) == (x == y));
            bool permutation = true;
            for (std::size_t i = 0; i < len; ++i) permutation = permutation && x[i] == static_cast<int>(i) + 1;
            REQUIRE(hash.is_permutation(l1, l1 + len) == permutation);
        }
    }
}

TEST_CASE("shuffles and reservoir samples are uniform") {
    std::mt19937_64 rng(14404);
    std::map<std::vector<int>, int> seen;
    for (int trial = 0; trial < 60000; ++trial) {
        std::vector<int> a{1, 2, 3};
        shuffle_uniform(a, rng);
        ++seen[a];
    }
    REQUIRE(seen.size() == 6);
    for (const auto& [permutation, count] : seen) CHECK(std::abs(count - 10000) < 600);

    std::vector<int> picked(10, 0);
    const std::vector<int> stream{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (int trial = 0; trial < 50000; ++trial) {
        const std::vector<int> sample = reservoir_sample(stream, 3, rng);
        REQUIRE(sample.size() == 3);
        for (int x : sample) ++picked[x];
    }
    for (int count : picked) CHECK(std::abs(count - 15000) < 900);
}
