package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class PersistentSegmentTreeTest {

    @Test
    void everyVersionKeepsItsOwnValues() {
        Random random = new Random(723);
        for (int iteration = 0; iteration < 50; iteration++) {
            int n = 1 + random.nextInt(30);
            long[] start = new long[n];
            for (int i = 0; i < n; i++) start[i] = random.nextInt(20);
            PersistentSegmentTree tree = new PersistentSegmentTree(n);
            List<Integer> roots = new ArrayList<>(List.of(tree.build(start)));
            List<long[]> arrays = new ArrayList<>();
            arrays.add(start.clone());
            for (int step = 0; step < 100; step++) {
                int from = random.nextInt(roots.size());
                int i = random.nextInt(n);
                long v = random.nextInt(20);
                long[] next = arrays.get(from).clone();
                int before = tree.nodeCount();
                if (random.nextBoolean()) {
                    roots.add(tree.add(roots.get(from), i, v));
                    next[i] += v;
                } else {
                    roots.add(tree.set(roots.get(from), i, v));
                    next[i] = v;
                }
                assertTrue(tree.nodeCount() - before <= 32 - Integer.numberOfLeadingZeros(n) + 2);
                arrays.add(next);
                int version = random.nextInt(roots.size());
                int l = random.nextInt(n + 1);
                int r = l + random.nextInt(n - l + 1);
                long expected = 0;
                for (int k = l; k < r; k++) expected += arrays.get(version)[k];
                assertEquals(expected, tree.query(roots.get(version), l, r));
            }
        }
    }

    @Test
    void rangeKthSmallestMatchesSorting() {
        RangeKthSmallest small = new RangeKthSmallest(new long[] {5, 1, 4, 1, 3});
        assertEquals(1L, small.kth(0, 5, 0));
        assertEquals(4L, small.kth(1, 4, 2));
        Random random = new Random(724);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(40);
            long[] a = new long[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(30) - 10;
            RangeKthSmallest kth = new RangeKthSmallest(a);
            for (int q = 0; q < 50; q++) {
                int l = random.nextInt(n);
                int r = l + 1 + random.nextInt(n - l);
                long[] part = Arrays.copyOfRange(a, l, r);
                Arrays.sort(part);
                int k = random.nextInt(r - l);
                assertEquals(part[k], kth.kth(l, r, k));
                long x = random.nextInt(34) - 12;
                long less = Arrays.stream(part).filter(v -> v < x).count();
                assertEquals(less, kth.countLess(l, r, x));
            }
        }
    }
}
