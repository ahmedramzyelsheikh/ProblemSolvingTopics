package algorithms.dp;

import java.util.Arrays;

public final class GridDp {

    private GridDp() {
    }

    public static long countGridPaths(String[] grid, long mod) {
        if (grid.length == 0 || grid[0].isEmpty()) throw new IllegalArgumentException("empty grid");
        int m = grid[0].length();
        long[] ways = new long[m];
        for (int r = 0; r < grid.length; r++) {
            if (grid[r].length() != m) throw new IllegalArgumentException("ragged grid");
            for (int c = 0; c < m; c++) {
                if (grid[r].charAt(c) == '*') ways[c] = 0;
                else if (r == 0 && c == 0) ways[c] = 1 % mod;
                else if (c > 0) ways[c] = (ways[c] + ways[c - 1]) % mod;
            }
        }
        return ways[m - 1];
    }

    public static long minPathSum(long[][] cost) {
        if (cost.length == 0 || cost[0].length == 0) throw new IllegalArgumentException("empty grid");
        int m = cost[0].length;
        long[] best = new long[m];
        Arrays.fill(best, Long.MAX_VALUE);
        for (int r = 0; r < cost.length; r++) {
            for (int c = 0; c < m; c++) {
                long from = r == 0 && c == 0 ? 0 : best[c];
                if (c > 0) from = Math.min(from, best[c - 1]);
                best[c] = from + cost[r][c];
            }
        }
        return best[m - 1];
    }

    public static int largestSquare(String[] grid) {
        if (grid.length == 0) return 0;
        int m = grid[0].length();
        int[] above = new int[m + 1];
        int[] row = new int[m + 1];
        int best = 0;
        for (String line : grid) {
            for (int c = 1; c <= m; c++) {
                row[c] = line.charAt(c - 1) == '1' ? 1 + Math.min(above[c], Math.min(above[c - 1], row[c - 1])) : 0;
                best = Math.max(best, row[c]);
            }
            int[] swap = above;
            above = row;
            row = swap;
        }
        return best;
    }
}
