package algorithms.dp;

public final class IntervalDp {

    public record ChainOrder(long cost, String order) {
    }

    private IntervalDp() {
    }

    public static ChainOrder matrixChain(long[] dims) {
        if (dims.length < 2) throw new IllegalArgumentException("need at least one matrix");
        int n = dims.length - 1;
        long[][] cost = new long[n][n];
        int[][] split = new int[n][n];
        for (int length = 2; length <= n; length++) {
            for (int i = 0; i + length <= n; i++) {
                int j = i + length - 1;
                cost[i][j] = Long.MAX_VALUE;
                for (int k = i; k < j; k++) {
                    long candidate = cost[i][k] + cost[k + 1][j] + dims[i] * dims[k + 1] * dims[j + 1];
                    if (candidate < cost[i][j]) {
                        cost[i][j] = candidate;
                        split[i][j] = k;
                    }
                }
            }
        }
        return new ChainOrder(cost[0][n - 1], render(split, 0, n - 1));
    }

    private static String render(int[][] split, int i, int j) {
        if (i == j) return "A" + (i + 1);
        return "(" + render(split, i, split[i][j]) + render(split, split[i][j] + 1, j) + ")";
    }

    public static long mergePiles(long[] piles) {
        int n = piles.length;
        if (n == 0) return 0;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + piles[i];
        long[][] cost = new long[n][n];
        for (int length = 2; length <= n; length++) {
            for (int i = 0; i + length <= n; i++) {
                int j = i + length - 1;
                long best = Long.MAX_VALUE;
                for (int k = i; k < j; k++) best = Math.min(best, cost[i][k] + cost[k + 1][j]);
                cost[i][j] = best + prefix[j + 1] - prefix[i];
            }
        }
        return cost[0][n - 1];
    }

    public static long removalGame(long[] a) {
        int n = a.length;
        if (n == 0) return 0;
        long[][] diff = new long[n][n];
        long total = 0;
        for (int i = 0; i < n; i++) {
            diff[i][i] = a[i];
            total += a[i];
        }
        for (int length = 2; length <= n; length++) {
            for (int i = 0; i + length <= n; i++) {
                int j = i + length - 1;
                diff[i][j] = Math.max(a[i] - diff[i + 1][j], a[j] - diff[i][j - 1]);
            }
        }
        return (total + diff[0][n - 1]) / 2;
    }
}
