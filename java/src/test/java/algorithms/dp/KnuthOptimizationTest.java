package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class KnuthOptimizationTest {

    @Test
    void matchesCubicIntervalDp() {
        assertEquals(18, KnuthOptimization.mergePiles(new long[] {4, 1, 1, 4}));
        assertEquals(16, KnuthOptimization.minCutCost(7, new long[] {1, 3, 4, 5}));
        assertEquals(22, KnuthOptimization.minCutCost(9, new long[] {5, 6, 1, 4, 2}));
        Random random = new Random(1105);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(25);
            long[] piles = new long[n];
            for (int i = 0; i < n; i++) piles[i] = 1 + random.nextInt(30);
            assertEquals(IntervalDp.mergePiles(piles), KnuthOptimization.mergePiles(piles));
            long length = 2 + random.nextInt(40);
            long[] cuts = new long[random.nextInt(10)];
            for (int i = 0; i < cuts.length; i++) cuts[i] = 1 + random.nextInt((int) length - 1);
            long[] sorted = Arrays.stream(cuts).distinct().sorted().toArray();
            int m = sorted.length + 2;
            long[] points = new long[m];
            System.arraycopy(sorted, 0, points, 1, sorted.length);
            points[m - 1] = length;
            long[][] cost = new long[m][m];
            for (int gap = 2; gap < m; gap++) {
                for (int i = 0; i + gap < m; i++) {
                    int j = i + gap;
                    long best = Long.MAX_VALUE;
                    for (int k = i + 1; k < j; k++) best = Math.min(best, cost[i][k] + cost[k][j]);
                    cost[i][j] = best + points[j] - points[i];
                }
            }
            assertEquals(cost[0][m - 1], KnuthOptimization.minCutCost(length, cuts));
        }
    }
}
