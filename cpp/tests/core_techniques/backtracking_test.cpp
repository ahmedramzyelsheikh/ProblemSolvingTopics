#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "core_techniques/backtracking.hpp"

using namespace ps::core_techniques;

TEST_CASE("subsets lists all 2^n subsets") {
    const auto all = subsets({1, 2, 3});
    CHECK(all.size() == 8);
    CHECK(all.front().empty());
    CHECK(all.back() == std::vector<long long>{1, 2, 3});
    std::set<std::vector<long long>> unique(all.begin(), all.end());
    CHECK(unique.size() == 8);
    CHECK(subsets({}).size() == 1);
}

TEST_CASE("unique permutations are sorted and distinct") {
    CHECK(unique_permutations("aabac") .size() == 20);
    CHECK(unique_permutations("aba") == std::vector<std::string>{"aab", "aba", "baa"});
    CHECK(unique_permutations("") == std::vector<std::string>{""});
    std::mt19937_64 rng(51);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::string s(rng() % 7, 'a');
        for (auto& c : s) c = static_cast<char>('a' + rng() % 3);
        std::string sorted = s;
        std::sort(sorted.begin(), sorted.end());
        std::vector<std::string> expected;
        do expected.push_back(sorted);
        while (std::next_permutation(sorted.begin(), sorted.end()));
        REQUIRE(unique_permutations(s) == expected);
    }
}

TEST_CASE("combinations in lexicographic order") {
    CHECK(combinations(4, 2) == std::vector<std::vector<int>>{{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}});
    CHECK(combinations(5, 0) == std::vector<std::vector<int>>{{}});
    CHECK(combinations(20, 10).size() == 184756);
    CHECK_THROWS_AS(combinations(2, 3), std::invalid_argument);
}

TEST_CASE("combination sum with unlimited reuse") {
    CHECK(combination_sum({2, 3, 6, 7}, 7) == std::vector<std::vector<long long>>{{2, 2, 3}, {7}});
    CHECK(combination_sum({2, 3, 5}, 8) == std::vector<std::vector<long long>>{{2, 2, 2, 2}, {2, 3, 3}, {3, 5}});
    CHECK(combination_sum({2}, 1).empty());
    CHECK(combination_sum({3, 3, 3}, 6) == std::vector<std::vector<long long>>{{3, 3}});
}

TEST_CASE("n queens with blocked squares") {
    const long long known[] = {1, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (int n = 1; n <= 10; ++n) {
        REQUIRE(count_queens(std::vector<std::string>(static_cast<std::size_t>(n), std::string(static_cast<std::size_t>(n), '.'))) == known[n]);
    }
    const std::vector<std::string> cses_sample{
        "........", "........", "..*.....", "........", "........", ".....**.", "...*....", "........"};
    CHECK(count_queens(cses_sample) == 65);
}

TEST_CASE("sudoku solver") {
    SudokuGrid grid{{
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9},
    }};
    const SudokuGrid original = grid;
    REQUIRE(solve_sudoku(grid));
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (original[r][c] != 0) REQUIRE(grid[r][c] == original[r][c]);
        }
        std::set<int> row(grid[r].begin(), grid[r].end());
        REQUIRE(row.size() == 9);
    }
    for (int c = 0; c < 9; ++c) {
        std::set<int> column;
        for (int r = 0; r < 9; ++r) column.insert(grid[r][c]);
        REQUIRE(column.size() == 9);
    }
    for (int b = 0; b < 9; ++b) {
        std::set<int> box;
        for (int k = 0; k < 9; ++k) box.insert(grid[(b / 3) * 3 + k / 3][(b % 3) * 3 + k % 3]);
        REQUIRE(box.size() == 9);
    }
    SudokuGrid invalid{};
    invalid[0][0] = 5;
    invalid[0][1] = 5;
    CHECK_FALSE(solve_sudoku(invalid));
    CHECK(invalid[0][2] == 0);
}

TEST_CASE("tower of hanoi needs 2^n - 1 legal moves") {
    for (int n = 0; n <= 10; ++n) {
        const auto moves = tower_of_hanoi(n);
        REQUIRE(moves.size() == (1u << n) - 1);
        std::vector<std::vector<int>> pegs(4);
        for (int disk = n; disk >= 1; --disk) pegs[1].push_back(disk);
        for (auto [from, to] : moves) {
            REQUIRE_FALSE(pegs[from].empty());
            const int disk = pegs[from].back();
            REQUIRE((pegs[to].empty() || pegs[to].back() > disk));
            pegs[from].pop_back();
            pegs[to].push_back(disk);
        }
        REQUIRE(pegs[3].size() == static_cast<std::size_t>(n));
    }
}
