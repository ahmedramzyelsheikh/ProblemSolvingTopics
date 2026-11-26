package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class SegmentTreeTest {

    @Test
    void pointUpdatesQueriesAndMaxRight() {
        SegmentTree<Long> sums = new SegmentTree<>(List.of(5L, 3L, 7L, 1L), 0L, Long::sum);
        assertEquals(16L, sums.query(0, 4));
        sums.set(2, 0L);
        assertEquals(3L, sums.query(1, 3));
        assertEquals(3, sums.maxRight(0, s -> s <= 8));
        Random random = new Random(706);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            long[] a = new long[n];
            List<Long> initial = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                a[i] = random.nextInt(20);
                initial.add(a[i]);
            }
            SegmentTree<Long> mins = new SegmentTree<>(initial, Long.MAX_VALUE, Math::min);
            SegmentTree<Long> s = new SegmentTree<>(initial, 0L, Long::sum);
            for (int step = 0; step < 200; step++) {
                int i = random.nextInt(n);
                long v = random.nextInt(20);
                mins.set(i, v);
                s.set(i, v);
                a[i] = v;
                int l = random.nextInt(n + 1);
                int r = l + random.nextInt(n - l + 1);
                long total = 0;
                long best = Long.MAX_VALUE;
                for (int k = l; k < r; k++) {
                    total += a[k];
                    best = Math.min(best, a[k]);
                }
                assertEquals(total, s.query(l, r));
                assertEquals(best, mins.query(l, r));
                assertEquals(v, s.get(i));
                long limit = random.nextInt(100);
                int expected = l;
                long running = 0;
                while (expected < n && running + a[expected] <= limit) running += a[expected++];
                assertEquals(expected, s.maxRight(l, x -> x <= limit));
            }
        }
    }
}
