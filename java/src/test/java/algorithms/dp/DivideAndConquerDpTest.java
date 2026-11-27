package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DivideAndConquerDpTest {

    @Test
    void matchesQuadraticDp() {
        assertEquals(110, DivideAndConquerDp.minSumOfSquaredGroups(new long[] {2, 3, 1, 2, 2, 3, 4, 1}, 3));
        assertEquals(164, DivideAndConquerDp.minSumOfSquaredGroups(new long[] {2, 3, 1, 2, 2, 3, 4, 1}, 2));
        Random random = new Random(1104);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(30);
            int groups = 1 + random.nextInt(n);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = 1 + random.nextInt(20);
            long[] prefix = new long[n + 1];
            for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + a[i];
            long[][] best = new long[groups + 1][n + 1];
            for (long[] row : best) Arrays.fill(row, Long.MAX_VALUE);
            best[0][0] = 0;
            for (int g = 1; g <= groups; g++) {
                for (int j = 1; j <= n; j++) {
                    for (int i = 0; i < j; i++) {
                        if (best[g - 1][i] == Long.MAX_VALUE) continue;
                        long s = prefix[j] - prefix[i];
                        best[g][j] = Math.min(best[g][j], best[g - 1][i] + s * s);
                    }
                }
            }
            assertEquals(best[groups][n], DivideAndConquerDp.minSumOfSquaredGroups(a, groups));
        }
    }
}
