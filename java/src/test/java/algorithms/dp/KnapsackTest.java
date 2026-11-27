package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class KnapsackTest {

    @Test
    void variantsMatchExhaustiveSearch() {
        assertEquals(13, Knapsack.zeroOne(new int[] {4, 8, 5, 3}, new long[] {5, 12, 8, 1}, 10));
        assertEquals(List.of(0, 2), Knapsack.zeroOneChoice(new int[] {4, 8, 5, 3}, new long[] {5, 12, 8, 1}, 10));
        assertEquals(17, Knapsack.unbounded(new int[] {3, 4}, new long[] {5, 7}, 10));
        assertEquals(List.of(2, 4, 5, 6, 7, 8, 9, 11, 13), Knapsack.subsetSums(new int[] {4, 2, 5, 2}));
        Random random = new Random(902);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(10);
            int[] w = new int[n];
            long[] v = new long[n];
            int[] cnt = new int[n];
            long[] wl = new long[n];
            int[] vi = new int[n];
            for (int i = 0; i < n; i++) {
                w[i] = 1 + random.nextInt(9);
                v[i] = random.nextInt(20);
                cnt[i] = random.nextInt(3);
                wl[i] = w[i];
                vi[i] = (int) v[i];
            }
            int cap = random.nextInt(30);
            long best = 0;
            TreeSet<Integer> sums = new TreeSet<>();
            for (int mask = 0; mask < 1 << n; mask++) {
                long weight = 0;
                long value = 0;
                for (int i = 0; i < n; i++) {
                    if ((mask >> i & 1) == 1) {
                        weight += w[i];
                        value += v[i];
                    }
                }
                if (weight > 0) sums.add((int) weight);
                if (weight <= cap) best = Math.max(best, value);
            }
            assertEquals(best, Knapsack.zeroOne(w, v, cap));
            assertEquals(best, Knapsack.byValue(wl, vi, cap));
            List<Integer> chosen = Knapsack.zeroOneChoice(w, v, cap);
            long cw = 0;
            long cv = 0;
            for (int i : chosen) {
                cw += w[i];
                cv += v[i];
            }
            assertTrue(cw <= cap);
            assertEquals(best, cv);
            assertEquals(new ArrayList<>(sums), Knapsack.subsetSums(w));
            long[] unbounded = new long[cap + 1];
            for (int c = 0; c <= cap; c++) {
                for (int i = 0; i < n; i++) if (w[i] <= c) unbounded[c] = Math.max(unbounded[c], unbounded[c - w[i]] + v[i]);
            }
            assertEquals(unbounded[cap], Knapsack.unbounded(w, v, cap));
            long bounded = 0;
            int[] take = new int[n];
            while (true) {
                long weight = 0;
                long value = 0;
                for (int i = 0; i < n; i++) {
                    weight += (long) w[i] * take[i];
                    value += v[i] * take[i];
                }
                if (weight <= cap) bounded = Math.max(bounded, value);
                int k = 0;
                while (k < n && take[k] == cnt[k]) take[k++] = 0;
                if (k == n) break;
                take[k]++;
            }
            assertEquals(bounded, Knapsack.bounded(w, v, cnt, cap));
        }
    }
}
