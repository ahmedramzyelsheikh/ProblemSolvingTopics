package algorithms.dp;

import java.util.Arrays;

public final class KnuthOptimization {

    private KnuthOptimization() {
    }

    public static long mergePiles(long[] piles) {
        int n = piles.length;
        if (n == 0) return 0;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + piles[i];
        long[][] cost = new long[n][n];
        int[][] opt = new int[n][n];
        for (int i = 0; i < n; i++) opt[i][i] = i;
        for (int length = 2; length <= n; length++) {
            for (int i = 0; i + length <= n; i++) {
                int j = i + length - 1;
                long best = Long.MAX_VALUE;
                for (int k = opt[i][j - 1]; k <= Math.min(j - 1, opt[i + 1][j]); k++) {
                    long candidate = cost[i][k] + cost[k + 1][j];
                    if (candidate < best) {
                        best = candidate;
                        opt[i][j] = k;
                    }
                }
                cost[i][j] = best + prefix[j + 1] - prefix[i];
            }
        }
        return cost[0][n - 1];
    }

    public static long minCutCost(long length, long[] cuts) {
        long[] sorted = Arrays.stream(cuts).distinct().sorted().toArray();
        for (long c : sorted) if (c <= 0 || c >= length) throw new IllegalArgumentException("cuts must be strictly inside the stick");
        int m = sorted.length + 2;
        long[] points = new long[m];
        System.arraycopy(sorted, 0, points, 1, sorted.length);
        points[m - 1] = length;
        long[][] cost = new long[m][m];
        int[][] opt = new int[m][m];
        for (int i = 0; i + 1 < m; i++) opt[i][i + 1] = i + 1;
        for (int gap = 2; gap < m; gap++) {
            for (int i = 0; i + gap < m; i++) {
                int j = i + gap;
                long best = Long.MAX_VALUE;
                for (int k = Math.max(i + 1, opt[i][j - 1]); k <= Math.min(j - 1, opt[i + 1][j]); k++) {
                    long candidate = cost[i][k] + cost[k][j];
                    if (candidate < best) {
                        best = candidate;
                        opt[i][j] = k;
                    }
                }
                cost[i][j] = best + points[j] - points[i];
            }
        }
        return cost[0][m - 1];
    }
}
