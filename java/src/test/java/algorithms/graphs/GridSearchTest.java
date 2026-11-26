package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class GridSearchTest {

    @Test
    void distancesMovesAndRegions() {
        String[] maze = {"A.#.", "..#.", "#...", "..#B"};
        int[][] distance = GridSearch.distances(maze, new int[][] {{0, 0}});
        assertEquals(6, distance[3][3]);
        assertEquals(-1, distance[0][2]);
        assertEquals(6, GridSearch.shortestMoves(maze, new int[] {0, 0}, new int[] {3, 3}).length());
        assertEquals("-", GridSearch.shortestMoves(new String[] {".#."}, new int[] {0, 0}, new int[] {0, 2}));
        assertEquals(3, GridSearch.countRegions(new String[] {".#.", "##.", "..#"}));
        Random random = new Random(504);
        for (int iteration = 0; iteration < 200; iteration++) {
            int rows = 1 + random.nextInt(8);
            int cols = 1 + random.nextInt(8);
            String[] grid = new String[rows];
            int walls = 0;
            for (int r = 0; r < rows; r++) {
                StringBuilder sb = new StringBuilder();
                for (int c = 0; c < cols; c++) {
                    boolean wall = random.nextInt(3) == 0;
                    sb.append(wall ? '#' : '.');
                    if (wall) walls++;
                }
                grid[r] = sb.toString();
            }
            List<List<Integer>> g = new ArrayList<>();
            for (int i = 0; i < rows * cols; i++) g.add(new ArrayList<>());
            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++) {
                    if (grid[r].charAt(c) == '#') continue;
                    for (int d = 0; d < 4; d++) {
                        int nr = r + GridSearch.ROW_STEP[d];
                        int nc = c + GridSearch.COLUMN_STEP[d];
                        if (GridSearch.inside(grid, nr, nc) && grid[nr].charAt(nc) == '.') g.get(r * cols + c).add(nr * cols + nc);
                    }
                }
            int sr = random.nextInt(rows);
            int sc = random.nextInt(cols);
            int[][] got = GridSearch.distances(grid, new int[][] {{sr, sc}});
            boolean open = grid[sr].charAt(sc) == '.';
            var expected = BreadthFirstSearch.multiSource(g, open ? new int[] {sr * cols + sc} : new int[0]);
            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++) {
                    int want = expected.distance()[r * cols + c];
                    assertEquals(want, got[r][c]);
                    if (!open || want == -1) continue;
                    String moves = GridSearch.shortestMoves(grid, new int[] {r, c}, new int[] {sr, sc});
                    assertEquals(want, moves.length());
                    int cr = r;
                    int cc = c;
                    for (char m : moves.toCharArray()) {
                        cr += m == 'U' ? -1 : m == 'D' ? 1 : 0;
                        cc += m == 'L' ? -1 : m == 'R' ? 1 : 0;
                        assertEquals('.', grid[cr].charAt(cc));
                    }
                    assertEquals(sr, cr);
                    assertEquals(sc, cc);
                }
            assertEquals(DepthFirstSearch.connectedComponents(g).count() - walls, GridSearch.countRegions(grid));
        }
    }
}
