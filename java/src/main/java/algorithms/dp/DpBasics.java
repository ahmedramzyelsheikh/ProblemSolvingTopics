package algorithms.dp;

import java.util.Arrays;

public final class DpBasics {

    private DpBasics() {
    }

    public static long countDiceSums(int n, long mod) {
        if (n < 0) throw new IllegalArgumentException("negative sum");
        long[] ways = new long[n + 1];
        ways[0] = 1 % mod;
        for (int s = 1; s <= n; s++) {
            for (int d = 1; d <= 6 && d <= s; d++) ways[s] = (ways[s] + ways[s - d]) % mod;
        }
        return ways[n];
    }

    public static int minCoins(int[] coins, int target) {
        requirePositive(coins);
        int[] best = new int[target + 1];
        Arrays.fill(best, Integer.MAX_VALUE);
        best[0] = 0;
        for (int s = 1; s <= target; s++) {
            for (int c : coins) {
                if (c <= s && best[s - c] != Integer.MAX_VALUE) best[s] = Math.min(best[s], best[s - c] + 1);
            }
        }
        return best[target] == Integer.MAX_VALUE ? -1 : best[target];
    }

    public static long countOrderedCoinSums(int[] coins, int target, long mod) {
        requirePositive(coins);
        long[] ways = new long[target + 1];
        ways[0] = 1 % mod;
        for (int s = 1; s <= target; s++) {
            for (int c : coins) {
                if (c <= s) ways[s] = (ways[s] + ways[s - c]) % mod;
            }
        }
        return ways[target];
    }

    public static long countCoinCombinations(int[] coins, int target, long mod) {
        requirePositive(coins);
        long[] ways = new long[target + 1];
        ways[0] = 1 % mod;
        for (int c : coins) {
            for (int s = c; s <= target; s++) ways[s] = (ways[s] + ways[s - c]) % mod;
        }
        return ways[target];
    }

    public static int minDigitRemovals(int n) {
        if (n < 0) throw new IllegalArgumentException("negative number");
        int[] steps = new int[n + 1];
        for (int x = 1; x <= n; x++) {
            int best = Integer.MAX_VALUE;
            for (int rest = x; rest > 0; rest /= 10) {
                int d = rest % 10;
                if (d > 0) best = Math.min(best, steps[x - d] + 1);
            }
            steps[x] = best;
        }
        return steps[n];
    }

    private static void requirePositive(int[] coins) {
        for (int c : coins) {
            if (c <= 0) throw new IllegalArgumentException("coin values must be positive");
        }
    }
}
