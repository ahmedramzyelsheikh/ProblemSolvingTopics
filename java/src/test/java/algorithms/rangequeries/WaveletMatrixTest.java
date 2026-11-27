package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class WaveletMatrixTest {

    @Test
    void smallExample() {
        WaveletMatrix wm = new WaveletMatrix(new long[] {5, 4, 5, 5, 2, 1, 5, 6, 1, 3});
        assertEquals(2L, wm.access(4));
        assertEquals(4L, wm.kthSmallest(0, 5, 1));
        assertEquals(3, wm.rank(5, 4));
        assertEquals(3, wm.countIn(3, 9, 1, 3));
    }

    @Test
    void queriesMatchBruteForce() {
        Random random = new Random(729);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            long limit = iteration % 3 == 0 ? 1_000_000_000_000L : 50;
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = (long) (random.nextDouble() * limit);
            WaveletMatrix wm = new WaveletMatrix(a);
            for (int i = 0; i < n; i++) assertEquals(a[i], wm.access(i));
            for (int q = 0; q < 50; q++) {
                int l = random.nextInt(n);
                int r = l + 1 + random.nextInt(n - l);
                long[] part = Arrays.copyOfRange(a, l, r);
                Arrays.sort(part);
                int k = random.nextInt(r - l);
                assertEquals(part[k], wm.kthSmallest(l, r, k));
                long x = random.nextBoolean() ? a[random.nextInt(n)] : (long) (random.nextDouble() * limit * 2);
                long less = Arrays.stream(part).filter(v -> v < x).count();
                assertEquals(less, wm.countLess(l, r, x));
                int prefix = random.nextInt(n + 1);
                long value = a[random.nextInt(n)];
                long rank = Arrays.stream(Arrays.copyOfRange(a, 0, prefix)).filter(v -> v == value).count();
                assertEquals(rank, wm.rank(value, prefix));
            }
        }
    }
}
