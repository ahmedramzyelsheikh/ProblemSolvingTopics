#include <doctest/doctest.h>

#include <functional>
#include <random>
#include <string>
#include <vector>

#include "dynamic_programming/broken_profile.hpp"

using namespace ps::dp;

namespace {

long long brute_tilings(std::vector<std::string> grid) {
    const int rows = static_cast<int>(grid.size());
    const int cols = rows == 0 ? 0 : static_cast<int>(grid[0].size());
    std::function<long long()> fill = [&]() -> long long {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '.') continue;
                long long total = 0;
                if (c + 1 < cols && grid[r][c + 1] == '.') {
                    grid[r][c] = grid[r][c + 1] = 'x';
                    total += fill();
                    grid[r][c] = grid[r][c + 1] = '.';
                }
                if (r + 1 < rows && grid[r + 1][c] == '.') {
                    grid[r][c] = grid[r + 1][c] = 'x';
                    total += fill();
                    grid[r][c] = grid[r + 1][c] = '.';
                }
                return total;
            }
        }
        return 1;
    };
    return fill();
}

}

TEST_CASE("broken profile DP counts domino tilings") {
    CHECK(count_domino_tilings(2, 3, 1'000'000'007) == 3);
    CHECK(count_domino_tilings(4, 7, 1'000'000'007) == 781);
    CHECK(count_domino_tilings(8, 8, 1'000'000'007) == 12988816);
    CHECK(count_domino_tilings(3, 3, 1'000'000'007) == 0);
    CHECK(count_domino_tilings({"..#", "...", "#.."}, 1'000'000'007) == brute_tilings({"..#", "...", "#.."}));
    std::mt19937_64 rng(1005);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int rows = 1 + static_cast<int>(rng() % 5);
        const int cols = 1 + static_cast<int>(rng() % 6);
        std::vector<std::string> grid(static_cast<std::size_t>(rows), std::string(static_cast<std::size_t>(cols), '.'));
        for (auto& row : grid) {
            for (auto& cell : row) {
                if (rng() % 5 == 0) cell = '#';
            }
        }
        REQUIRE(count_domino_tilings(grid, 1'000'000'007) == brute_tilings(grid));
    }
}
