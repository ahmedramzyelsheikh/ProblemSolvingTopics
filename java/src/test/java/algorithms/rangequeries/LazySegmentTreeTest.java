package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Random;
import org.junit.jupiter.api.Test;

class LazySegmentTreeTest {

    @Test
    void rangeAddAndAssignMatchBruteForce() {
        LazySegmentTree tree = new LazySegmentTree(new long[] {1, 2, 3, 4, 5});
        tree.rangeAdd(1, 4, 10);
        assertEquals(45, tree.sum(0, 5));
        tree.rangeAssign(2, 5, 7);
        assertEquals(1 + 12 + 21, tree.sum(0, 5));
        assertEquals(1, tree.min(0, 5));
        assertEquals(12, tree.max(1, 3));
        assertThrows(IndexOutOfBoundsException.class, () -> tree.sum(2, 2));
        Random random = new Random(707);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(21) - 10;
            LazySegmentTree t = new LazySegmentTree(a);
            for (int step = 0; step < 200; step++) {
                int l = random.nextInt(n);
                int r = l + 1 + random.nextInt(n - l);
                long v = random.nextInt(21) - 10;
                if (random.nextBoolean()) {
                    t.rangeAdd(l, r, v);
                    for (int k = l; k < r; k++) a[k] += v;
                } else {
                    t.rangeAssign(l, r, v);
                    for (int k = l; k < r; k++) a[k] = v;
                }
                l = random.nextInt(n);
                r = l + 1 + random.nextInt(n - l);
                long sum = 0;
                long min = Long.MAX_VALUE;
                long max = Long.MIN_VALUE;
                for (int k = l; k < r; k++) {
                    sum += a[k];
                    min = Math.min(min, a[k]);
                    max = Math.max(max, a[k]);
                }
                var summary = t.query(l, r);
                assertEquals(sum, summary.sum());
                assertEquals(min, summary.min());
                assertEquals(max, summary.max());
            }
        }
    }
}
