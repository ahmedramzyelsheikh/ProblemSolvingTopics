package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Random;
import org.junit.jupiter.api.Test;

class FenwickTreeTest {

    private static long sum(long[] a, int l, int r) {
        long s = 0;
        for (int k = l; k < r; k++) s += a[k];
        return s;
    }

    @Test
    void pointUpdatesPrefixSumsAndLowerBound() {
        FenwickTree tree = new FenwickTree(new long[] {3, 1, 4, 1, 5});
        assertEquals(8, tree.prefixSum(3));
        assertEquals(6, tree.rangeSum(1, 4));
        tree.add(2, 10);
        assertEquals(14, tree.rangeSum(2, 3));
        assertEquals(1, tree.lowerBound(4));
        assertEquals(5, tree.lowerBound(100));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.add(5, 1));
        Random random = new Random(703);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(50);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(10);
            FenwickTree f = new FenwickTree(a);
            for (int step = 0; step < 200; step++) {
                int i = random.nextInt(n);
                if (random.nextBoolean()) {
                    long d = random.nextInt(10);
                    f.add(i, d);
                    a[i] += d;
                }
                int l = random.nextInt(n + 1);
                int r = l + random.nextInt(n - l + 1);
                assertEquals(sum(a, l, r), f.rangeSum(l, r));
                long target = random.nextInt(200);
                int expected = 0;
                long prefix = 0;
                while (expected < n && prefix + a[expected] < target) prefix += a[expected++];
                if (target <= 0) expected = 0;
                assertEquals(expected, f.lowerBound(target));
            }
        }
    }

    @Test
    void rangeUpdateRangeQuery() {
        Random random = new Random(704);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(50);
            long[] a = new long[n];
            RangeFenwickTree f = new RangeFenwickTree(n);
            for (int step = 0; step < 200; step++) {
                int l = random.nextInt(n + 1);
                int r = l + random.nextInt(n - l + 1);
                if (random.nextBoolean()) {
                    long d = random.nextInt(21) - 10;
                    f.rangeAdd(l, r, d);
                    for (int k = l; k < r; k++) a[k] += d;
                }
                l = random.nextInt(n + 1);
                r = l + random.nextInt(n - l + 1);
                assertEquals(sum(a, l, r), f.rangeSum(l, r));
                int i = random.nextInt(n);
                assertEquals(a[i], f.pointValue(i));
            }
        }
    }

    @Test
    void twoDimensionalRectangleSums() {
        Random random = new Random(705);
        for (int iteration = 0; iteration < 50; iteration++) {
            int rows = 1 + random.nextInt(12);
            int cols = 1 + random.nextInt(12);
            long[][] g = new long[rows][cols];
            FenwickTree2D f = new FenwickTree2D(rows, cols);
            for (int step = 0; step < 200; step++) {
                int r = random.nextInt(rows);
                int c = random.nextInt(cols);
                long d = random.nextInt(9) - 4;
                f.add(r, c, d);
                g[r][c] += d;
                int r1 = random.nextInt(rows + 1);
                int r2 = r1 + random.nextInt(rows - r1 + 1);
                int c1 = random.nextInt(cols + 1);
                int c2 = c1 + random.nextInt(cols - c1 + 1);
                long s = 0;
                for (int x = r1; x < r2; x++) for (int y = c1; y < c2; y++) s += g[x][y];
                assertEquals(s, f.rectangleSum(r1, c1, r2, c2));
            }
        }
    }
}
