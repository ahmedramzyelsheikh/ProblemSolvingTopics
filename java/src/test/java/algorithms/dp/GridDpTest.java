package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class GridDpTest {

    private long paths;
    private long cheapest;

    private void walk(long[][] cost, int r, int c, long sum) {
        if (r >= cost.length || c >= cost[0].length) return;
        sum += cost[r][c];
        if (r == cost.length - 1 && c == cost[0].length - 1) {
            cheapest = Math.min(cheapest, sum);
            return;
        }
        walk(cost, r + 1, c, sum);
        walk(cost, r, c + 1, sum);
    }

    private void count(String[] grid, int r, int c) {
        if (r >= grid.length || c >= grid[0].length() || grid[r].charAt(c) == '*') return;
        if (r == grid.length - 1 && c == grid[0].length() - 1) {
            paths++;
            return;
        }
        count(grid, r + 1, c);
        count(grid, r, c + 1);
    }

    @Test
    void gridResultsMatchBruteForce() {
        assertEquals(3, GridDp.countGridPaths(new String[] {"....", ".*..", "...*", "*..."}, 1_000_000_007));
        assertEquals(7, GridDp.minPathSum(new long[][] {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}));
        assertEquals(2, GridDp.largestSquare(new String[] {"10100", "10111", "11111", "10010"}));
        Random random = new Random(905);
        for (int iteration = 0; iteration < 200; iteration++) {
            int rows = 1 + random.nextInt(5);
            int cols = 1 + random.nextInt(5);
            String[] grid = new String[rows];
            String[] ones = new String[rows];
            long[][] cost = new long[rows][cols];
            for (int r = 0; r < rows; r++) {
                StringBuilder g = new StringBuilder();
                StringBuilder o = new StringBuilder();
                for (int c = 0; c < cols; c++) {
                    g.append(random.nextInt(4) == 0 ? '*' : '.');
                    cost[r][c] = random.nextInt(10);
                    o.append(random.nextInt(3) != 0 ? '1' : '0');
                }
                grid[r] = g.toString();
                ones[r] = o.toString();
            }
            paths = 0;
            cheapest = Long.MAX_VALUE;
            walk(cost, 0, 0, 0);
            count(grid, 0, 0);
            assertEquals(paths, GridDp.countGridPaths(grid, 1_000_000_007));
            assertEquals(cheapest, GridDp.minPathSum(cost));
            int side = 0;
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    for (int s = 1; r + s <= rows && c + s <= cols; s++) {
                        boolean full = true;
                        for (int i = r; i < r + s; i++) for (int j = c; j < c + s; j++) full &= ones[i].charAt(j) == '1';
                        if (full) side = Math.max(side, s);
                    }
                }
            }
            assertEquals(side, GridDp.largestSquare(ones));
        }
    }
}
