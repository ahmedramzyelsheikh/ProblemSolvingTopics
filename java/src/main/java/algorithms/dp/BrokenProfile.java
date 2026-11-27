package algorithms.dp;

public final class BrokenProfile {

    private BrokenProfile() {
    }

    public static long countDominoTilings(int rows, int cols, long mod) {
        if (rows < 0 || cols < 0) throw new IllegalArgumentException("negative size");
        if (rows == 0 || cols == 0) return 1 % mod;
        String[] grid = new String[rows];
        java.util.Arrays.fill(grid, ".".repeat(cols));
        return countDominoTilings(grid, mod);
    }

    public static long countDominoTilings(String[] input, long mod) {
        if (input.length == 0) return 1 % mod;
        int rows = input.length;
        int cols = input[0].length();
        char[][] grid = new char[rows][];
        for (int r = 0; r < rows; r++) {
            if (input[r].length() != cols) throw new IllegalArgumentException("ragged grid");
            grid[r] = input[r].toCharArray();
        }
        if (cols > rows) {
            char[][] turned = new char[cols][rows];
            for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) turned[c][r] = grid[r][c];
            grid = turned;
            int swap = rows;
            rows = cols;
            cols = swap;
        }
        if (cols > 20) throw new IllegalArgumentException("profile too wide");
        int states = 1 << cols;
        long[] ways = new long[states];
        ways[0] = 1 % mod;
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                long[] next = new long[states];
                int bit = 1 << c;
                boolean blocked = grid[r][c] != '.';
                for (int mask = 0; mask < states; mask++) {
                    long w = ways[mask];
                    if (w == 0) continue;
                    if ((mask & bit) != 0) {
                        if (!blocked) next[mask ^ bit] = (next[mask ^ bit] + w) % mod;
                        continue;
                    }
                    if (blocked) {
                        next[mask] = (next[mask] + w) % mod;
                        continue;
                    }
                    if (r + 1 < rows && grid[r + 1][c] == '.') next[mask | bit] = (next[mask | bit] + w) % mod;
                    if (c + 1 < cols && grid[r][c + 1] == '.' && (mask & bit << 1) == 0) next[mask | bit << 1] = (next[mask | bit << 1] + w) % mod;
                }
                ways = next;
            }
        }
        return ways[0];
    }
}
