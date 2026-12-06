#include <doctest/doctest.h>

#include <algorithm>
#include <climits>
#include <random>
#include <string>
#include <vector>

#include "game_theory/minimax.hpp"

using namespace ps::game_theory;

namespace {

GameTree random_tree(std::mt19937_64& rng, int depth, int branching) {
    GameTree tree;
    const auto build = [&](auto&& self, int level) -> int {
        const int id = static_cast<int>(tree.children.size());
        tree.children.emplace_back();
        tree.value.push_back(static_cast<int>(rng() % 41) - 20);
        if (level == depth) return id;
        const int count = 1 + static_cast<int>(rng() % static_cast<unsigned>(branching));
        for (int k = 0; k < count; ++k) {
            const int child = self(self, level + 1);
            tree.children[id].push_back(child);
        }
        return id;
    };
    build(build, 0);
    return tree;
}

// Plain minimax on tic-tac-toe, no pruning, as the reference.
int tic_tac_toe_minimax(std::string& board, char to_move) {
    static const int lines[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    for (const auto& l : lines) {
        if (board[l[0]] != '.' && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]]) return board[l[0]] == 'X' ? 1 : -1;
    }
    if (board.find('.') == std::string::npos) return 0;
    int best = to_move == 'X' ? -2 : 2;
    for (int cell = 0; cell < 9; ++cell) {
        if (board[cell] != '.') continue;
        board[cell] = to_move;
        const int v = tic_tac_toe_minimax(board, to_move == 'X' ? 'O' : 'X');
        board[cell] = '.';
        best = to_move == 'X' ? std::max(best, v) : std::min(best, v);
    }
    return best;
}

long long brute_end_game(const std::vector<long long>& a, int i, int j) {
    if (i > j) return 0;
    return std::max(a[i] - brute_end_game(a, i + 1, j), a[j] - brute_end_game(a, i, j - 1));
}

}

TEST_CASE("alpha-beta returns the minimax value and visits no more nodes") {
    std::mt19937_64 rng(13401);
    long long total_minimax = 0;
    long long total_alpha_beta = 0;
    for (int iteration = 0; iteration < 300; ++iteration) {
        const GameTree tree = random_tree(rng, 1 + static_cast<int>(rng() % 6), 1 + static_cast<int>(rng() % 4));
        long long plain = 0;
        long long pruned = 0;
        const int expected = minimax(tree, 0, iteration % 2 == 0, plain);
        REQUIRE(alpha_beta(tree, 0, INT_MIN, INT_MAX, iteration % 2 == 0, pruned) == expected);
        REQUIRE(pruned <= plain);
        total_minimax += plain;
        total_alpha_beta += pruned;
    }
    CHECK(total_alpha_beta < total_minimax);
}

TEST_CASE("tic-tac-toe with alpha-beta") {
    CHECK(tic_tac_toe_value(".........", 'X') == 0);
    CHECK(tic_tac_toe_value("XX.OO....", 'X') == 1);
    CHECK(tic_tac_toe_value("XX.OO....", 'O') == -1);
    std::mt19937_64 rng(13402);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::string board = ".........";
        char to_move = 'X';
        const int moves = static_cast<int>(rng() % 6);
        for (int k = 0; k < moves; ++k) {
            int cell;
            do cell = static_cast<int>(rng() % 9);
            while (board[cell] != '.');
            board[cell] = to_move;
            to_move = to_move == 'X' ? 'O' : 'X';
        }
        std::string copy = board;
        REQUIRE(tic_tac_toe_value(board, to_move) == tic_tac_toe_minimax(copy, to_move));
    }
}

TEST_CASE("take-from-either-end game") {
    CHECK(end_game_difference({1, 5, 2}) == -2);
    CHECK(end_game_difference({1, 5, 233, 7}) == 222);
    std::mt19937_64 rng(13403);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 13);
        for (auto& x : a) x = static_cast<long long>(rng() % 21) - 5;
        REQUIRE(end_game_difference(a) == brute_end_game(a, 0, static_cast<int>(a.size()) - 1));
    }
}
