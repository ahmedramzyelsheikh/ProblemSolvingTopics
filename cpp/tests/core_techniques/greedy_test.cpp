#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

#include "core_techniques/greedy.hpp"

using namespace ps::core_techniques;

TEST_CASE("activity selection picks the most non-overlapping intervals") {
    CHECK(max_non_overlapping({{3, 5}, {4, 9}, {5, 8}}) == 2);
    CHECK(max_non_overlapping({}) == 0);
    std::mt19937_64 rng(31);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<Interval> intervals(rng() % 9);
        for (auto& i : intervals) {
            i.start = static_cast<long long>(rng() % 15);
            i.end = i.start + 1 + static_cast<long long>(rng() % 5);
        }
        std::size_t best = 0;
        for (unsigned mask = 0; mask < (1u << intervals.size()); ++mask) {
            std::vector<Interval> chosen;
            for (std::size_t k = 0; k < intervals.size(); ++k)
                if (mask >> k & 1) chosen.push_back(intervals[k]);
            std::sort(chosen.begin(), chosen.end(), [](auto& a, auto& b) { return a.start < b.start; });
            bool ok = true;
            for (std::size_t k = 1; k < chosen.size(); ++k) ok = ok && chosen[k - 1].end <= chosen[k].start;
            if (ok) best = std::max(best, chosen.size());
        }
        REQUIRE(max_non_overlapping(intervals) == best);
    }
}

TEST_CASE("tasks and deadlines: shortest processing time first") {
    CHECK(tasks_and_deadlines({{6, 10}, {8, 15}, {5, 12}}) == 2);
    std::mt19937_64 rng(32);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<Task> tasks(1 + rng() % 6);
        for (auto& t : tasks) {
            t.duration = 1 + static_cast<long long>(rng() % 10);
            t.deadline = static_cast<long long>(rng() % 30);
        }
        std::vector<std::size_t> order(tasks.size());
        std::iota(order.begin(), order.end(), 0);
        long long best = std::numeric_limits<long long>::min();
        do {
            long long time = 0;
            long long reward = 0;
            for (auto k : order) {
                time += tasks[k].duration;
                reward += tasks[k].deadline - time;
            }
            best = std::max(best, reward);
        } while (std::next_permutation(order.begin(), order.end()));
        REQUIRE(tasks_and_deadlines(tasks) == best);
    }
}

TEST_CASE("smallest sum that cannot be formed") {
    CHECK(smallest_unreachable_sum({2, 9, 1, 2, 7}) == 6);
    CHECK(smallest_unreachable_sum({}) == 1);
    std::mt19937_64 rng(33);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> coins(rng() % 9);
        for (auto& c : coins) c = 1 + static_cast<long long>(rng() % 12);
        std::vector<bool> possible(200, false);
        for (unsigned mask = 0; mask < (1u << coins.size()); ++mask) {
            long long sum = 0;
            for (std::size_t k = 0; k < coins.size(); ++k)
                if (mask >> k & 1) sum += coins[k];
            possible[static_cast<std::size_t>(sum)] = true;
        }
        long long expected = 1;
        while (possible[static_cast<std::size_t>(expected)]) ++expected;
        REQUIRE(smallest_unreachable_sum(coins) == expected);
    }
}

TEST_CASE("minimum jumps to the last index") {
    CHECK(min_jumps({2, 3, 1, 1, 4}) == 2);
    CHECK(min_jumps({3, 2, 1, 0, 4}) == -1);
    CHECK(min_jumps({0}) == 0);
    std::mt19937_64 rng(34);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(1 + rng() % 12);
        for (auto& x : a) x = static_cast<long long>(rng() % 4);
        std::vector<int> distance(a.size(), -1);
        std::queue<std::size_t> queue;
        distance[0] = 0;
        queue.push(0);
        while (!queue.empty()) {
            const auto i = queue.front();
            queue.pop();
            for (std::size_t j = i + 1; j <= std::min(a.size() - 1, i + static_cast<std::size_t>(a[i])); ++j) {
                if (distance[j] < 0) {
                    distance[j] = distance[i] + 1;
                    queue.push(j);
                }
            }
        }
        REQUIRE(min_jumps(a) == distance.back());
    }
}

TEST_CASE("gas station start") {
    CHECK(gas_station_start({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}) == 3);
    CHECK(gas_station_start({2, 3, 4}, {3, 4, 3}) == -1);
    std::mt19937_64 rng(35);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::size_t n = 1 + rng() % 8;
        std::vector<long long> gas(n);
        std::vector<long long> cost(n);
        for (std::size_t k = 0; k < n; ++k) {
            gas[k] = static_cast<long long>(rng() % 6);
            cost[k] = static_cast<long long>(rng() % 6);
        }
        long long expected = -1;
        for (std::size_t start = 0; start < n && expected < 0; ++start) {
            long long tank = 0;
            bool ok = true;
            for (std::size_t step = 0; step < n && ok; ++step) {
                const auto k = (start + step) % n;
                tank += gas[k] - cost[k];
                ok = tank >= 0;
            }
            if (ok) expected = static_cast<long long>(start);
        }
        const long long actual = gas_station_start(gas, cost);
        REQUIRE((actual >= 0) == (expected >= 0));
        if (actual >= 0) {
            long long tank = 0;
            for (std::size_t step = 0; step < n; ++step) {
                const auto k = (static_cast<std::size_t>(actual) + step) % n;
                tank += gas[k] - cost[k];
                REQUIRE(tank >= 0);
            }
        }
    }
}

TEST_CASE("fractional knapsack takes items by value density") {
    CHECK(fractional_knapsack({{10, 60}, {20, 100}, {30, 120}}, 50) == doctest::Approx(240.0));
    CHECK(fractional_knapsack({{5, 10}}, 0) == doctest::Approx(0.0));
    std::mt19937_64 rng(36);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<Item> items(1 + rng() % 6);
        for (auto& item : items) {
            item.weight = 1 + static_cast<long long>(rng() % 10);
            item.value = static_cast<long long>(rng() % 50);
        }
        const long long capacity = static_cast<long long>(rng() % 40);
        std::vector<std::size_t> order(items.size());
        std::iota(order.begin(), order.end(), 0);
        double best = 0;
        do {
            double total = 0;
            long long left = capacity;
            for (auto k : order) {
                const long long taken = std::min(left, items[k].weight);
                total += static_cast<double>(items[k].value) * static_cast<double>(taken) / static_cast<double>(items[k].weight);
                left -= taken;
            }
            best = std::max(best, total);
        } while (std::next_permutation(order.begin(), order.end()));
        REQUIRE(fractional_knapsack(items, capacity) == doctest::Approx(best));
    }
}

TEST_CASE("greedy coin change is optimal only for canonical systems") {
    const auto fewest = [](const std::vector<long long>& coins, long long amount) {
        std::vector<long long> best(static_cast<std::size_t>(amount) + 1, -1);
        best[0] = 0;
        for (long long v = 1; v <= amount; ++v)
            for (long long c : coins)
                if (c <= v && best[static_cast<std::size_t>(v - c)] >= 0) {
                    const long long candidate = best[static_cast<std::size_t>(v - c)] + 1;
                    auto& slot = best[static_cast<std::size_t>(v)];
                    if (slot < 0 || candidate < slot) slot = candidate;
                }
        return best[static_cast<std::size_t>(amount)];
    };
    for (long long amount = 0; amount <= 300; ++amount) {
        REQUIRE(greedy_coin_count({1, 5, 10, 25}, amount) == fewest({1, 5, 10, 25}, amount));
    }
    CHECK(greedy_coin_count({1, 3, 4}, 6) == 3);
    CHECK(fewest({1, 3, 4}, 6) == 2);
    CHECK(greedy_coin_count({4, 7}, 10) == -1);
    CHECK(fewest({4, 7}, 11) == 2);
}
