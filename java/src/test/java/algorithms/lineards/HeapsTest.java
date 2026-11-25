package algorithms.lineards;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.lineards.Heaps.BinaryHeap;
import algorithms.lineards.Heaps.RunningMedian;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.PriorityQueue;
import java.util.Random;
import org.junit.jupiter.api.Test;

class HeapsTest {

    @Test
    void binaryHeapMatchesPriorityQueue() {
        Random random = new Random(111);
        BinaryHeap<Long> mine = new BinaryHeap<>(Comparator.naturalOrder());
        PriorityQueue<Long> reference = new PriorityQueue<>();
        for (int step = 0; step < 50000; step++) {
            if (reference.isEmpty() || random.nextInt(3) > 0) {
                long v = random.nextInt(1000);
                mine.push(v);
                reference.add(v);
            } else {
                assertEquals(reference.peek(), mine.top());
                assertEquals(reference.poll(), mine.pop());
            }
            assertEquals(reference.size(), mine.size());
        }
        assertThrows(IllegalStateException.class, () -> new BinaryHeap<Integer>(Comparator.naturalOrder()).pop());
    }

    @Test
    void heapifyProducesAValidHeap() {
        Random random = new Random(112);
        for (int iteration = 0; iteration < 100; iteration++) {
            List<Long> values = new ArrayList<>();
            for (int k = random.nextInt(200); k > 0; k--) values.add((long) random.nextInt(50));
            BinaryHeap<Long> heap = new BinaryHeap<>(values, Comparator.reverseOrder());
            List<Long> raw = heap.raw();
            for (int i = 1; i < raw.size(); i++) assertTrue(raw.get((i - 1) / 2) >= raw.get(i));
            values.sort(Comparator.reverseOrder());
            for (long expected : values) assertEquals(expected, heap.pop());
        }
    }

    @Test
    void kLargestElements() {
        assertEquals(List.of(6L, 5L), Heaps.kLargest(new long[] {3, 2, 1, 5, 6, 4}, 2));
        assertTrue(Heaps.kLargest(new long[] {1, 2}, 0).isEmpty());
        assertEquals(List.of(2L, 1L), Heaps.kLargest(new long[] {1, 2}, 5));
        Random random = new Random(113);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = random.longs(random.nextInt(30), 0, 20).toArray();
            int k = random.nextInt(35);
            List<Long> expected = new ArrayList<>();
            for (long x : a) expected.add(x);
            expected.sort(Comparator.reverseOrder());
            assertEquals(expected.subList(0, Math.min(k, expected.size())), Heaps.kLargest(a, k));
        }
    }

    @Test
    void mergeKSortedLists() {
        assertEquals(List.of(1L, 1L, 2L, 3L, 4L, 4L, 5L, 6L),
                Heaps.mergeKSorted(List.of(new long[] {1, 4, 5}, new long[] {1, 3, 4}, new long[] {2, 6})));
        assertTrue(Heaps.mergeKSorted(List.of()).isEmpty());
        assertTrue(Heaps.mergeKSorted(List.of(new long[0], new long[0])).isEmpty());
    }

    @Test
    void runningMedianWithTwoHeaps() {
        RunningMedian median = new RunningMedian();
        assertThrows(IllegalStateException.class, median::median);
        List<Long> seen = new ArrayList<>();
        Random random = new Random(114);
        for (int step = 0; step < 2000; step++) {
            long x = random.nextInt(100) - 50;
            median.add(x);
            seen.add(x);
            List<Long> sorted = new ArrayList<>(seen);
            Collections.sort(sorted);
            int n = sorted.size();
            assertEquals(sorted.get((n - 1) / 2), median.lowerMedian());
            double expected = n % 2 == 1 ? sorted.get(n / 2) : (sorted.get(n / 2 - 1) + (double) sorted.get(n / 2)) / 2;
            assertEquals(expected, median.median(), 1e-9);
        }
    }

    private static long brute(List<Long> piles) {
        if (piles.size() <= 1) return 0;
        long best = Long.MAX_VALUE;
        for (int i = 0; i < piles.size(); i++) {
            for (int j = i + 1; j < piles.size(); j++) {
                List<Long> next = new ArrayList<>();
                for (int k = 0; k < piles.size(); k++) if (k != i && k != j) next.add(piles.get(k));
                next.add(piles.get(i) + piles.get(j));
                best = Math.min(best, piles.get(i) + piles.get(j) + brute(next));
            }
        }
        return best;
    }

    @Test
    void minimumTotalMergeCost() {
        assertEquals(29, Heaps.minMergeCost(new long[] {4, 3, 2, 6}));
        assertEquals(0, Heaps.minMergeCost(new long[] {5}));
        assertEquals(0, Heaps.minMergeCost(new long[0]));
        Random random = new Random(115);
        for (int iteration = 0; iteration < 100; iteration++) {
            long[] sizes = random.longs(1 + random.nextInt(6), 1, 21).toArray();
            List<Long> piles = new ArrayList<>();
            for (long s : sizes) piles.add(s);
            assertEquals(brute(piles), Heaps.minMergeCost(sizes));
        }
    }
}
