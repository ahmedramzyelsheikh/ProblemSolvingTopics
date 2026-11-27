package algorithms.dp;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class Knapsack {

    private Knapsack() {
    }

    public static long zeroOne(int[] weights, long[] values, int capacity) {
        checkItems(weights.length, values.length);
        long[] best = new long[capacity + 1];
        for (int i = 0; i < weights.length; i++) {
            for (int c = capacity; c >= weights[i]; c--) best[c] = Math.max(best[c], best[c - weights[i]] + values[i]);
        }
        return best[capacity];
    }

    public static List<Integer> zeroOneChoice(int[] weights, long[] values, int capacity) {
        checkItems(weights.length, values.length);
        int n = weights.length;
        long[][] best = new long[n + 1][capacity + 1];
        for (int i = 1; i <= n; i++) {
            for (int c = 0; c <= capacity; c++) {
                best[i][c] = best[i - 1][c];
                if (weights[i - 1] <= c) best[i][c] = Math.max(best[i][c], best[i - 1][c - weights[i - 1]] + values[i - 1]);
            }
        }
        List<Integer> chosen = new ArrayList<>();
        for (int i = n, c = capacity; i > 0; i--) {
            if (best[i][c] == best[i - 1][c]) continue;
            chosen.add(i - 1);
            c -= weights[i - 1];
        }
        Collections.reverse(chosen);
        return chosen;
    }

    public static long unbounded(int[] weights, long[] values, int capacity) {
        checkItems(weights.length, values.length);
        long[] best = new long[capacity + 1];
        for (int c = 1; c <= capacity; c++) {
            for (int i = 0; i < weights.length; i++) {
                if (weights[i] <= c) best[c] = Math.max(best[c], best[c - weights[i]] + values[i]);
            }
        }
        return best[capacity];
    }

    public static long bounded(int[] weights, long[] values, int[] counts, int capacity) {
        checkItems(weights.length, values.length);
        checkItems(weights.length, counts.length);
        List<Integer> splitWeights = new ArrayList<>();
        List<Long> splitValues = new ArrayList<>();
        for (int i = 0; i < weights.length; i++) {
            int left = counts[i];
            for (int take = 1; left > 0; take *= 2) {
                int part = Math.min(take, left);
                splitWeights.add(weights[i] * part);
                splitValues.add(values[i] * part);
                left -= part;
            }
        }
        return zeroOne(splitWeights.stream().mapToInt(Integer::intValue).toArray(), splitValues.stream().mapToLong(Long::longValue).toArray(), capacity);
    }

    public static List<Integer> subsetSums(int[] values) {
        int total = 0;
        for (int v : values) {
            if (v < 0) throw new IllegalArgumentException("values must be non-negative");
            total += v;
        }
        boolean[] reachable = new boolean[total + 1];
        reachable[0] = true;
        for (int v : values) {
            for (int s = total; s >= v; s--) reachable[s] |= reachable[s - v];
        }
        List<Integer> sums = new ArrayList<>();
        for (int s = 1; s <= total; s++) if (reachable[s]) sums.add(s);
        return sums;
    }

    public static long byValue(long[] weights, int[] values, long capacity) {
        checkItems(weights.length, values.length);
        int total = Arrays.stream(values).sum();
        long[] lightest = new long[total + 1];
        Arrays.fill(lightest, Long.MAX_VALUE);
        lightest[0] = 0;
        for (int i = 0; i < weights.length; i++) {
            for (int s = total; s >= values[i]; s--) {
                if (lightest[s - values[i]] != Long.MAX_VALUE) lightest[s] = Math.min(lightest[s], lightest[s - values[i]] + weights[i]);
            }
        }
        for (int s = total; s > 0; s--) if (lightest[s] <= capacity) return s;
        return 0;
    }

    private static void checkItems(int a, int b) {
        if (a != b) throw new IllegalArgumentException("every item needs a weight and a value");
    }
}
