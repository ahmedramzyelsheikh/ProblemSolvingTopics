package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Map;
import java.util.Random;
import java.util.TreeMap;
import org.junit.jupiter.api.Test;

class DynamicSegmentTreeTest {

    @Test
    void hugeCoordinatesUseFewNodes() {
        DynamicSegmentTree tree = new DynamicSegmentTree(-1_000_000_000_000L, 1_000_000_000_000L);
        tree.add(-999_999_999_999L, 5);
        tree.add(123_456_789_012L, 7);
        assertEquals(12L, tree.query(-1_000_000_000_000L, 1_000_000_000_000L));
        assertEquals(7L, tree.query(0, 1_000_000_000_000L));
        assertTrue(tree.nodeCount() <= 2 * 42);
        assertEquals(123_456_789_012L, tree.lowerBound(6));
    }

    @Test
    void matchesAMapOfPoints() {
        Random random = new Random(725);
        for (int iteration = 0; iteration < 100; iteration++) {
            long low = -random.nextInt(1000);
            long high = low + 1 + random.nextInt(2000);
            DynamicSegmentTree tree = new DynamicSegmentTree(low, high);
            TreeMap<Long, Long> points = new TreeMap<>();
            for (int step = 0; step < 100; step++) {
                long p = low + (long) (random.nextDouble() * (high - low));
                long d = random.nextInt(5);
                tree.add(p, d);
                points.merge(p, d, Long::sum);
                long l = low + (long) (random.nextDouble() * (high - low + 1));
                long r = l + (long) (random.nextDouble() * (high - l + 1));
                long expected = 0;
                for (Map.Entry<Long, Long> e : points.subMap(l, r).entrySet()) expected += e.getValue();
                assertEquals(expected, tree.query(l, r));
                long target = random.nextInt(60);
                long running = 0;
                long answer = target <= 0 ? low : high;
                if (target > 0) {
                    for (Map.Entry<Long, Long> e : points.entrySet()) {
                        running += e.getValue();
                        if (running >= target) {
                            answer = e.getKey();
                            break;
                        }
                    }
                }
                assertEquals(answer, tree.lowerBound(target));
            }
        }
    }
}
