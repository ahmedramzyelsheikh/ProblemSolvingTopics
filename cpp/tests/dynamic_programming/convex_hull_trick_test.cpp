#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <vector>

#include "dynamic_programming/convex_hull_trick.hpp"

using namespace ps::dp;

TEST_CASE("Li Chao tree and monotone hull answer minimum-of-lines queries") {
    std::mt19937_64 rng(1102);
    for (int iteration = 0; iteration < 200; ++iteration) {
        LiChaoTree tree(-50, 50);
        std::vector<Line> lines;
        for (int step = 0; step < 40; ++step) {
            if (lines.empty() || rng() % 2 == 0) {
                const Line line{static_cast<long long>(rng() % 41) - 20, static_cast<long long>(rng() % 201) - 100};
                lines.push_back(line);
                tree.add_line(line.slope, line.intercept);
            }
            const long long x = static_cast<long long>(rng() % 101) - 50;
            long long best = LLONG_MAX;
            for (const auto& l : lines) best = std::min(best, l.at(x));
            REQUIRE(tree.query(x) == best);
        }
        MonotoneCht hull;
        std::vector<Line> sorted;
        long long slope = 30;
        long long x = -40;
        for (int step = 0; step < 40; ++step) {
            if (sorted.empty() || rng() % 2 == 0) {
                slope -= static_cast<long long>(rng() % 3);
                const Line line{slope, static_cast<long long>(rng() % 201) - 100};
                sorted.push_back(line);
                hull.add_line(line.slope, line.intercept);
            }
            x += static_cast<long long>(rng() % 3);
            long long best = LLONG_MAX;
            for (const auto& l : sorted) best = std::min(best, l.at(x));
            REQUIRE(hull.query(x) == best);
        }
    }
    CHECK(frog_min_cost({1, 2, 3, 4, 5}, 6) == 20);
    std::mt19937_64 frog_rng(1103);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(frog_rng() % 25);
        std::vector<long long> h(static_cast<std::size_t>(n));
        long long current = static_cast<long long>(frog_rng() % 10);
        for (auto& v : h) {
            current += 1 + static_cast<long long>(frog_rng() % 10);
            v = current;
        }
        const long long c = static_cast<long long>(frog_rng() % 50);
        std::vector<long long> best(static_cast<std::size_t>(n), LLONG_MAX);
        best[0] = 0;
        for (int j = 1; j < n; ++j) {
            for (int i = 0; i < j; ++i) best[j] = std::min(best[j], best[i] + (h[j] - h[i]) * (h[j] - h[i]) + c);
        }
        REQUIRE(frog_min_cost(h, c) == best[n - 1]);
    }
}
