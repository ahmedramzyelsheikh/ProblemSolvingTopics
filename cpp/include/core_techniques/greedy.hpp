#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

#include "core_techniques/sweep_line.hpp"

namespace ps::core_techniques {

inline std::size_t max_non_overlapping(std::vector<Interval> intervals) {
    std::sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b) { return a.end < b.end; });
    std::size_t count = 0;
    long long free_from = std::numeric_limits<long long>::min();
    for (const auto& interval : intervals) {
        if (interval.start >= free_from) {
            ++count;
            free_from = interval.end;
        }
    }
    return count;
}

struct Task {
    long long duration;
    long long deadline;
};

inline long long tasks_and_deadlines(std::vector<Task> tasks) {
    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) { return a.duration < b.duration; });
    long long time = 0;
    long long reward = 0;
    for (const auto& task : tasks) {
        time += task.duration;
        reward += task.deadline - time;
    }
    return reward;
}

inline long long smallest_unreachable_sum(std::vector<long long> coins) {
    std::sort(coins.begin(), coins.end());
    long long reachable_below = 1;
    for (long long coin : coins) {
        if (coin <= 0) throw std::invalid_argument("coins must be positive");
        if (coin > reachable_below) break;
        reachable_below += coin;
    }
    return reachable_below;
}

inline int min_jumps(const std::vector<long long>& max_jump) {
    const std::size_t n = max_jump.size();
    if (n <= 1) return 0;
    long long farthest = 0;
    long long current_end = 0;
    int jumps = 0;
    for (std::size_t i = 0; i + 1 < n; ++i) {
        const auto position = static_cast<long long>(i);
        if (position > farthest) return -1;
        farthest = std::max(farthest, position + max_jump[i]);
        if (position == current_end) {
            ++jumps;
            current_end = farthest;
            if (current_end >= static_cast<long long>(n - 1)) return jumps;
        }
    }
    return -1;
}

inline long long gas_station_start(const std::vector<long long>& gas, const std::vector<long long>& cost) {
    if (gas.size() != cost.size()) throw std::invalid_argument("gas and cost differ in size");
    long long total = 0;
    long long tank = 0;
    long long start = 0;
    for (std::size_t i = 0; i < gas.size(); ++i) {
        const long long balance = gas[i] - cost[i];
        total += balance;
        tank += balance;
        if (tank < 0) {
            start = static_cast<long long>(i) + 1;
            tank = 0;
        }
    }
    return gas.empty() || total < 0 ? -1 : start;
}

struct Item {
    long long weight;
    long long value;
};

inline double fractional_knapsack(std::vector<Item> items, long long capacity) {
    for (const auto& item : items) {
        if (item.weight <= 0 || item.value < 0) throw std::invalid_argument("invalid item");
    }
    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return static_cast<__int128>(a.value) * b.weight > static_cast<__int128>(b.value) * a.weight;
    });
    double total = 0;
    long long left = capacity;
    for (const auto& item : items) {
        if (left <= 0) break;
        const long long taken = std::min(left, item.weight);
        total += static_cast<double>(item.value) * static_cast<double>(taken) / static_cast<double>(item.weight);
        left -= taken;
    }
    return total;
}

inline long long greedy_coin_count(std::vector<long long> coins, long long amount) {
    std::sort(coins.rbegin(), coins.rend());
    long long count = 0;
    for (long long coin : coins) {
        if (coin <= 0) throw std::invalid_argument("coins must be positive");
        count += amount / coin;
        amount %= coin;
    }
    return amount == 0 ? count : -1;
}

}
