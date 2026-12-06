#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <map>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "advanced_techniques/constructive.hpp"

using namespace ps::advanced_techniques;

namespace {

long long inversions(const std::vector<int>& p) {
    long long count = 0;
    for (std::size_t i = 0; i < p.size(); ++i) {
        for (std::size_t j = i + 1; j < p.size(); ++j) count += p[i] > p[j];
    }
    return count;
}

// Erdős–Gallai: a non-increasing sequence is graphic iff the sum is even and for every k,
// Σ_{i ≤ k} d_i ≤ k(k − 1) + Σ_{i > k} min(d_i, k).
bool graphic(std::vector<int> d) {
    std::sort(d.rbegin(), d.rend());
    long long sum = 0;
    for (int x : d) sum += x;
    if (sum % 2 != 0) return false;
    long long prefix = 0;
    for (std::size_t k = 1; k <= d.size(); ++k) {
        prefix += d[k - 1];
        long long right = 0;
        for (std::size_t i = k; i < d.size(); ++i) right += std::min<long long>(d[i], static_cast<long long>(k));
        if (prefix > static_cast<long long>(k * (k - 1)) + right) return false;
    }
    return true;
}

}

TEST_CASE("permutations with exactly k inversions") {
    CHECK(permutation_with_inversions(4, 0) == std::vector<int>{1, 2, 3, 4});
    CHECK(permutation_with_inversions(4, 6) == std::vector<int>{4, 3, 2, 1});
    CHECK(permutation_with_inversions(4, 4) == std::vector<int>{4, 2, 1, 3});
    for (int n = 1; n <= 8; ++n) {
        for (long long k = 0; k <= static_cast<long long>(n) * (n - 1) / 2; ++k) {
            std::vector<int> p = permutation_with_inversions(n, k);
            REQUIRE(static_cast<int>(p.size()) == n);
            REQUIRE(inversions(p) == k);
            std::sort(p.begin(), p.end());
            for (int i = 0; i < n; ++i) REQUIRE(p[i] == i + 1);
        }
    }
}

TEST_CASE("Havel-Hakimi builds a simple graph exactly when the sequence is graphic") {
    CHECK_FALSE(havel_hakimi({3, 3, 1, 1}).has_value());
    CHECK(havel_hakimi({2, 2, 2}).has_value());
    std::mt19937_64 rng(14601);
    for (int iteration = 0; iteration < 2000; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 8);
        std::vector<int> d(static_cast<std::size_t>(n));
        for (auto& x : d) x = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto edges = havel_hakimi(d);
        REQUIRE(edges.has_value() == graphic(d));
        if (!edges) continue;
        std::vector<int> degree(static_cast<std::size_t>(n), 0);
        std::set<std::pair<int, int>> seen;
        for (auto [u, v] : *edges) {
            REQUIRE(u != v);
            REQUIRE(seen.insert({std::min(u, v), std::max(u, v)}).second);
            ++degree[u];
            ++degree[v];
        }
        REQUIRE(degree == d);
    }
}

TEST_CASE("rearranging so that no equal values are adjacent") {
    std::mt19937_64 rng(14602);
    for (int iteration = 0; iteration < 1000; ++iteration) {
        std::vector<int> a(rng() % 15);
        const int distinct = 1 + static_cast<int>(rng() % 4);
        for (auto& x : a) x = static_cast<int>(rng() % static_cast<unsigned>(distinct));
        std::map<int, int> frequency;
        int highest = 0;
        for (int x : a) highest = std::max(highest, ++frequency[x]);
        const bool possible = highest <= (static_cast<int>(a.size()) + 1) / 2;
        const std::vector<int> result = rearrange_no_adjacent_equal(a);
        if (!possible) {
            REQUIRE(result.empty());
            continue;
        }
        std::vector<int> sorted_a = a;
        std::vector<int> sorted_r = result;
        std::sort(sorted_a.begin(), sorted_a.end());
        std::sort(sorted_r.begin(), sorted_r.end());
        REQUIRE(sorted_a == sorted_r);
        for (std::size_t i = 0; i + 1 < result.size(); ++i) REQUIRE(result[i] != result[i + 1]);
    }
}
