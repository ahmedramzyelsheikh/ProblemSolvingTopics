package algorithms.dp;

import java.util.ArrayDeque;
import java.util.Deque;

public final class MonotonicQueueDp {

    private MonotonicQueueDp() {
    }

    public static long jumpGameMaxScore(long[] a, int k) {
        if (a.length == 0) throw new IllegalArgumentException("empty array");
        if (k < 1) throw new IllegalArgumentException("jump length must be positive");
        int n = a.length;
        long[] best = new long[n];
        Deque<Integer> window = new ArrayDeque<>();
        best[0] = a[0];
        window.addLast(0);
        for (int i = 1; i < n; i++) {
            while (window.peekFirst() < i - k) window.pollFirst();
            best[i] = a[i] + best[window.peekFirst()];
            while (!window.isEmpty() && best[window.peekLast()] <= best[i]) window.pollLast();
            window.addLast(i);
        }
        return best[n - 1];
    }

    public static long boundedKnapsack(int[] weights, long[] values, int[] counts, int capacity) {
        if (weights.length != values.length || weights.length != counts.length) throw new IllegalArgumentException("one value and count per weight");
        long[] best = new long[capacity + 1];
        long[] next = new long[capacity + 1];
        int[] windowT = new int[capacity + 1];
        long[] windowKey = new long[capacity + 1];
        for (int item = 0; item < weights.length; item++) {
            int w = weights[item];
            long v = values[item];
            int c = counts[item];
            if (w <= 0) throw new IllegalArgumentException("weights must be positive");
            for (int r = 0; r < w && r <= capacity; r++) {
                int head = 0;
                int tail = 0;
                for (int t = 0; r + t * w <= capacity; t++) {
                    long key = best[r + t * w] - t * v;
                    while (tail > head && windowKey[tail - 1] <= key) tail--;
                    windowT[tail] = t;
                    windowKey[tail++] = key;
                    while (windowT[head] < t - c) head++;
                    next[r + t * w] = windowKey[head] + t * v;
                }
            }
            long[] swap = best;
            best = next;
            next = swap;
        }
        return best[capacity];
    }
}
