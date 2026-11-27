package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MonotonicQueueDpTest {

    @Test
    void matchesQuadraticDp() {
        assertEquals(7, MonotonicQueueDp.jumpGameMaxScore(new long[] {1, -1, -2, 4, -7, 3}, 2));
        assertEquals(17, MonotonicQueueDp.jumpGameMaxScore(new long[] {10, -5, -2, 4, 0, 3}, 3));
        assertEquals(10, MonotonicQueueDp.boundedKnapsack(new int[] {2, 3}, new long[] {3, 4}, new int[] {3, 1}, 7));
        Random random = new Random(1101);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(30);
            int k = 1 + random.nextInt(6);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(41) - 20;
            long[] best = new long[n];
            Arrays.fill(best, Long.MIN_VALUE);
            best[0] = a[0];
            for (int i = 1; i < n; i++) {
                for (int j = Math.max(0, i - k); j < i; j++) best[i] = Math.max(best[i], best[j] + a[i]);
            }
            assertEquals(best[n - 1], MonotonicQueueDp.jumpGameMaxScore(a, k));
            int items = 1 + random.nextInt(5);
            int[] w = new int[items];
            long[] v = new long[items];
            int[] c = new int[items];
            for (int i = 0; i < items; i++) {
                w[i] = 1 + random.nextInt(6);
                v[i] = random.nextInt(15);
                c[i] = random.nextInt(5);
            }
            int cap = random.nextInt(40);
            long[] plain = new long[cap + 1];
            for (int i = 0; i < items; i++) {
                for (int copy = 0; copy < c[i]; copy++) {
                    for (int s = cap; s >= w[i]; s--) plain[s] = Math.max(plain[s], plain[s - w[i]] + v[i]);
                }
            }
            assertEquals(plain[cap], MonotonicQueueDp.boundedKnapsack(w, v, c, cap));
        }
    }
}
