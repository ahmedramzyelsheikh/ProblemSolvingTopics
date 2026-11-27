package algorithms.dp;

import java.util.Arrays;

public final class DivideAndConquerDp {

    @FunctionalInterface
    public interface Cost {
        long of(int from, int to);
    }

    private DivideAndConquerDp() {
    }

    public static long partitionMinCost(int n, int groups, Cost cost) {
        if (groups < 1 || groups > n) throw new IllegalArgumentException("need 1 <= groups <= n");
        long[] previous = new long[n + 1];
        long[] current = new long[n + 1];
        Arrays.fill(previous, Long.MAX_VALUE);
        for (int j = 1; j <= n; j++) previous[j] = cost.of(0, j);
        for (int g = 2; g <= groups; g++) {
            Arrays.fill(current, Long.MAX_VALUE);
            solve(previous, current, cost, g, n, g - 1, n - 1);
            long[] swap = previous;
            previous = current;
            current = swap;
        }
        return previous[n];
    }

    private static void solve(long[] previous, long[] current, Cost cost, int lo, int hi, int optLo, int optHi) {
        if (lo > hi) return;
        int mid = lo + (hi - lo) / 2;
        long best = Long.MAX_VALUE;
        int bestSplit = optLo;
        for (int i = optLo; i <= Math.min(mid - 1, optHi); i++) {
            if (previous[i] == Long.MAX_VALUE) continue;
            long candidate = previous[i] + cost.of(i, mid);
            if (candidate < best) {
                best = candidate;
                bestSplit = i;
            }
        }
        current[mid] = best;
        solve(previous, current, cost, lo, mid - 1, optLo, bestSplit);
        solve(previous, current, cost, mid + 1, hi, bestSplit, optHi);
    }

    public static long minSumOfSquaredGroups(long[] a, int groups) {
        long[] prefix = new long[a.length + 1];
        for (int i = 0; i < a.length; i++) prefix[i + 1] = prefix[i] + a[i];
        return partitionMinCost(a.length, groups, (i, j) -> (prefix[j] - prefix[i]) * (prefix[j] - prefix[i]));
    }
}
