#include <doctest/doctest.h>

#include <random>
#include <string>
#include <vector>

#include "graphs/bfs.hpp"
#include "graphs/dfs.hpp"
#include "graphs/grid.hpp"

using namespace ps::graphs;

TEST_CASE("grid BFS, path letters and regions") {
    const std::vector<std::string> maze{"A.#.", "..#.", "#...", "..#B"};
    const auto distance = grid_distances(maze, {{0, 0}});
    CHECK(distance[3][3] == 6);
    CHECK(distance[0][2] == -1);
    CHECK(shortest_moves(maze, {0, 0}, {3, 3}).size() == 6);
    CHECK(shortest_moves(std::vector<std::string>{".#."}, {0, 0}, {0, 2}) == "-");
    CHECK(count_regions(std::vector<std::string>{".#.", "##.", "..#"}) == 3);
    std::mt19937_64 rng(504);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int rows = 1 + static_cast<int>(rng() % 8);
        const int cols = 1 + static_cast<int>(rng() % 8);
        std::vector<std::string> grid(static_cast<std::size_t>(rows), std::string(static_cast<std::size_t>(cols), '.'));
        for (auto& row : grid)
            for (auto& c : row) c = rng() % 3 == 0 ? '#' : '.';
        Graph g(static_cast<std::size_t>(rows * cols));
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c) {
                if (grid[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == '#') continue;
                for (std::size_t d = 0; d < 4; ++d) {
                    const int nr = r + kRowStep[d];
                    const int nc = c + kColumnStep[d];
                    if (inside(grid, nr, nc) && grid[static_cast<std::size_t>(nr)][static_cast<std::size_t>(nc)] == '.')
                        g[static_cast<std::size_t>(r * cols + c)].push_back(nr * cols + nc);
                }
            }
        const int sr = static_cast<int>(rng() % static_cast<unsigned>(rows));
        const int sc = static_cast<int>(rng() % static_cast<unsigned>(cols));
        const auto got = grid_distances(grid, {{sr, sc}});
        const bool open = grid[static_cast<std::size_t>(sr)][static_cast<std::size_t>(sc)] == '.';
        const auto expected = multi_source_bfs(g, open ? std::vector<int>{sr * cols + sc} : std::vector<int>{});
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c) {
                const int want = expected.distance[static_cast<std::size_t>(r * cols + c)];
                REQUIRE(got[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == want);
                if (!open || want == -1) continue;
                const auto moves = shortest_moves(grid, {r, c}, {sr, sc});
                REQUIRE(moves.size() == static_cast<std::size_t>(want));
                int cr = r;
                int cc = c;
                for (char m : moves) {
                    cr += m == 'U' ? -1 : m == 'D' ? 1 : 0;
                    cc += m == 'L' ? -1 : m == 'R' ? 1 : 0;
                    REQUIRE(grid[static_cast<std::size_t>(cr)][static_cast<std::size_t>(cc)] == '.');
                }
                REQUIRE(cr == sr);
                REQUIRE(cc == sc);
            }
        int open_cells = 0;
        for (const auto& row : grid)
            for (char ch : row) open_cells += ch == '.' ? 1 : 0;
        REQUIRE(count_regions(grid) == connected_components(g).count - (rows * cols - open_cells));
    }
}
