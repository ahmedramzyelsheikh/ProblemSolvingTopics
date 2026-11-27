#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <functional>
#include <random>
#include <string>
#include <vector>

#include "dynamic_programming/grid_dp.hpp"

using namespace ps::dp;

TEST_CASE("grid paths, minimum path sums and largest squares") {
    CHECK(count_grid_paths({"....", ".*..", "...*", "*..."}, 1'000'000'007) == 3);
    CHECK(min_path_sum({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}) == 7);
    CHECK(largest_square({"10100", "10111", "11111", "10010"}) == 2);
    std::mt19937_64 rng(905);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int rows = 1 + static_cast<int>(rng() % 5);
        const int cols = 1 + static_cast<int>(rng() % 5);
        std::vector<std::string> grid(static_cast<std::size_t>(rows), std::string(static_cast<std::size_t>(cols), '.'));
        std::vector<std::vector<long long>> cost(static_cast<std::size_t>(rows), std::vector<long long>(static_cast<std::size_t>(cols)));
        std::vector<std::string> ones(static_cast<std::size_t>(rows), std::string(static_cast<std::size_t>(cols), '0'));
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (rng() % 4 == 0) grid[r][c] = '*';
                cost[r][c] = static_cast<long long>(rng() % 10);
                if (rng() % 3 != 0) ones[r][c] = '1';
            }
        }
        long long paths = 0;
        long long cheapest = LLONG_MAX;
        std::function<void(int, int, long long)> walk = [&](int r, int c, long long sum) {
            if (r >= rows || c >= cols) return;
            sum += cost[r][c];
            if (r == rows - 1 && c == cols - 1) {
                cheapest = std::min(cheapest, sum);
                return;
            }
            walk(r + 1, c, sum);
            walk(r, c + 1, sum);
        };
        std::function<void(int, int)> count = [&](int r, int c) {
            if (r >= rows || c >= cols || grid[r][c] == '*') return;
            if (r == rows - 1 && c == cols - 1) {
                ++paths;
                return;
            }
            count(r + 1, c);
            count(r, c + 1);
        };
        walk(0, 0, 0);
        count(0, 0);
        REQUIRE(count_grid_paths(grid, 1'000'000'007) == paths);
        REQUIRE(min_path_sum(cost) == cheapest);
        int side = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                for (int s = 1; r + s <= rows && c + s <= cols; ++s) {
                    bool full = true;
                    for (int i = r; i < r + s; ++i) {
                        for (int j = c; j < c + s; ++j) full = full && ones[i][j] == '1';
                    }
                    if (full) side = std::max(side, s);
                }
            }
        }
        REQUIRE(largest_square(ones) == side);
    }
}
