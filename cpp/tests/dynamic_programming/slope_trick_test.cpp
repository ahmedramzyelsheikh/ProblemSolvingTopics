#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "dynamic_programming/slope_trick.hpp"

using namespace ps::dp;

TEST_CASE("slope trick functions match an explicit table") {
    const long long low = -300;
    const long long high = 300;
    const auto index = [&](long long x) { return static_cast<std::size_t>(x - low); };
    std::mt19937_64 rng(1107);
    for (int iteration = 0; iteration < 150; ++iteration) {
        SlopeTrick f;
        std::vector<long long> table(static_cast<std::size_t>(high - low + 1), 0);
        const auto at = [&](long long x) {
            if (x < low) return table[0] + (table[0] - table[1]) * (low - x);
            if (x > high) return table.back() + (table.back() - table[table.size() - 2]) * (x - high);
            return table[index(x)];
        };
        for (int step = 0; step < 40; ++step) {
            const long long a = static_cast<long long>(rng() % 21) - 10;
            std::vector<long long> next = table;
            switch (rng() % 7) {
                case 0:
                    f.add_x_minus_a(a);
                    for (long long x = low; x <= high; ++x) next[index(x)] += std::max(0LL, x - a);
                    break;
                case 1:
                    f.add_a_minus_x(a);
                    for (long long x = low; x <= high; ++x) next[index(x)] += std::max(0LL, a - x);
                    break;
                case 2:
                    f.add_abs(a);
                    for (long long x = low; x <= high; ++x) next[index(x)] += x > a ? x - a : a - x;
                    break;
                case 3: {
                    f.clear_right();
                    long long running = LLONG_MAX;
                    for (long long x = low; x <= high; ++x) {
                        running = std::min(running, table[index(x)]);
                        next[index(x)] = running;
                    }
                    break;
                }
                case 4: {
                    f.clear_left();
                    long long running = LLONG_MAX;
                    for (long long x = high; x >= low; --x) {
                        running = std::min(running, table[index(x)]);
                        next[index(x)] = running;
                    }
                    break;
                }
                case 5: {
                    const long long d = static_cast<long long>(rng() % 5) - 2;
                    f.shift(d);
                    for (long long x = low; x <= high; ++x) next[index(x)] = at(x - d);
                    break;
                }
                default:
                    f.add_constant(a);
                    for (auto& value : next) value += a;
            }
            table.swap(next);
            for (long long x = -40; x <= 40; x += 3) REQUIRE(f.evaluate(x) == table[index(x)]);
            REQUIRE(f.min_value() == *std::min_element(table.begin(), table.end()));
        }
    }
}

TEST_CASE("making sequences monotone with minimum total change") {
    CHECK(min_cost_non_decreasing({3, 1, 2}) == 2);
    CHECK(min_cost_strictly_increasing({2, 1, 5, 11, 5, 9, 11}) == 9);
    CHECK(min_cost_strictly_increasing({5, 4, 3, 2, 1}) == 12);
    std::mt19937_64 rng(1108);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 12);
        std::vector<long long> a(static_cast<std::size_t>(n));
        for (auto& x : a) x = static_cast<long long>(rng() % 15);
        std::vector<long long> values = a;
        std::sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());
        std::vector<long long> best(values.size(), 0);
        for (int i = 0; i < n; ++i) {
            long long running = LLONG_MAX;
            for (std::size_t j = 0; j < values.size(); ++j) {
                running = std::min(running, best[j]);
                best[j] = running + (a[i] > values[j] ? a[i] - values[j] : values[j] - a[i]);
            }
        }
        REQUIRE(min_cost_non_decreasing(a) == *std::min_element(best.begin(), best.end()));
    }
}
