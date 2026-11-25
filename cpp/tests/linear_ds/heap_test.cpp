#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <queue>
#include <random>
#include <stdexcept>
#include <vector>

#include "linear_ds/heap.hpp"

using namespace ps::linear_ds;

TEST_CASE("binary heap matches std::priority_queue") {
    std::mt19937_64 rng(111);
    BinaryHeap<long long> mine;
    std::priority_queue<long long, std::vector<long long>, std::greater<long long>> reference;
    for (int step = 0; step < 50000; ++step) {
        if (reference.empty() || rng() % 3) {
            const auto v = static_cast<long long>(rng() % 1000);
            mine.push(v);
            reference.push(v);
        } else {
            REQUIRE(mine.top() == reference.top());
            REQUIRE(mine.pop() == reference.top());
            reference.pop();
        }
        REQUIRE(mine.size() == reference.size());
    }
    BinaryHeap<int> empty;
    CHECK_THROWS_AS(empty.pop(), std::out_of_range);
}

TEST_CASE("heapify in O(n) produces a valid heap") {
    std::mt19937_64 rng(112);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::vector<long long> values(rng() % 200);
        for (auto& v : values) v = static_cast<long long>(rng() % 50);
        BinaryHeap<long long, std::greater<long long>> heap(values);
        const auto& raw = heap.raw();
        for (std::size_t i = 1; i < raw.size(); ++i) REQUIRE(raw[(i - 1) / 2] >= raw[i]);
        std::sort(values.rbegin(), values.rend());
        for (long long expected : values) REQUIRE(heap.pop() == expected);
    }
}

TEST_CASE("k largest elements") {
    CHECK(k_largest({3, 2, 1, 5, 6, 4}, 2) == std::vector<long long>{6, 5});
    CHECK(k_largest({1, 2}, 0).empty());
    CHECK(k_largest({1, 2}, 5) == std::vector<long long>{2, 1});
    std::mt19937_64 rng(113);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 30);
        for (auto& x : a) x = static_cast<long long>(rng() % 20);
        const std::size_t k = rng() % 35;
        std::vector<long long> expected = a;
        std::sort(expected.rbegin(), expected.rend());
        expected.resize(std::min(k, expected.size()));
        REQUIRE(k_largest(a, k) == expected);
    }
}

TEST_CASE("merge k sorted lists") {
    CHECK(merge_k_sorted({{1, 4, 5}, {1, 3, 4}, {2, 6}}) == std::vector<long long>{1, 1, 2, 3, 4, 4, 5, 6});
    CHECK(merge_k_sorted({}).empty());
    CHECK(merge_k_sorted({{}, {}}).empty());
}

TEST_CASE("running median with two heaps") {
    RunningMedian median;
    CHECK_THROWS_AS(median.median(), std::out_of_range);
    std::vector<long long> seen;
    std::mt19937_64 rng(114);
    for (int step = 0; step < 2000; ++step) {
        const auto x = static_cast<long long>(rng() % 100) - 50;
        median.add(x);
        seen.push_back(x);
        std::vector<long long> sorted = seen;
        std::sort(sorted.begin(), sorted.end());
        const std::size_t n = sorted.size();
        REQUIRE(median.lower_median() == sorted[(n - 1) / 2]);
        const double expected = n % 2 ? static_cast<double>(sorted[n / 2]) : (static_cast<double>(sorted[n / 2 - 1]) + static_cast<double>(sorted[n / 2])) / 2.0;
        REQUIRE(median.median() == doctest::Approx(expected));
    }
}

TEST_CASE("minimum total cost to merge piles") {
    CHECK(min_merge_cost({4, 3, 2, 6}) == 29);
    CHECK(min_merge_cost({5}) == 0);
    CHECK(min_merge_cost({}) == 0);
    std::mt19937_64 rng(115);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::vector<long long> sizes(1 + rng() % 6);
        for (auto& s : sizes) s = 1 + static_cast<long long>(rng() % 20);
        std::function<long long(std::vector<long long>)> brute = [&](std::vector<long long> piles) -> long long {
            if (piles.size() <= 1) return 0;
            long long best = -1;
            for (std::size_t i = 0; i < piles.size(); ++i)
                for (std::size_t j = i + 1; j < piles.size(); ++j) {
                    std::vector<long long> next;
                    for (std::size_t k = 0; k < piles.size(); ++k)
                        if (k != i && k != j) next.push_back(piles[k]);
                    next.push_back(piles[i] + piles[j]);
                    const long long cost = piles[i] + piles[j] + brute(next);
                    if (best < 0 || cost < best) best = cost;
                }
            return best;
        };
        REQUIRE(min_merge_cost(sizes) == brute(sizes));
    }
}
