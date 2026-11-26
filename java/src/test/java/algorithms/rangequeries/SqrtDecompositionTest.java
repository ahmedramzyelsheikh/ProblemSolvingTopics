package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class SqrtDecompositionTest {

    @Test
    void rangeAddSumAndMin() {
        SqrtDecomposition blocks = new SqrtDecomposition(new long[] {4, 1, 7, 3, 8, 2, 6, 5, 9}, 3);
        assertEquals(3, blocks.blockSize());
        blocks.rangeAdd(2, 7, 10);
        assertEquals(95, blocks.rangeSum(0, 9));
        assertEquals(5, blocks.rangeMin(2, 9));
        Random random = new Random(708);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(21) - 10;
            SqrtDecomposition s = new SqrtDecomposition(a, 1 + random.nextInt(9));
            for (int step = 0; step < 200; step++) {
                int l = random.nextInt(n + 1);
                int r = l + random.nextInt(n - l + 1);
                long d = random.nextInt(21) - 10;
                s.rangeAdd(l, r, d);
                for (int k = l; k < r; k++) a[k] += d;
                l = random.nextInt(n);
                r = l + 1 + random.nextInt(n - l);
                long sum = 0;
                long min = Long.MAX_VALUE;
                for (int k = l; k < r; k++) {
                    sum += a[k];
                    min = Math.min(min, a[k]);
                }
                assertEquals(sum, s.rangeSum(l, r));
                assertEquals(min, s.rangeMin(l, r));
            }
        }
    }
}
