package algorithms.lineards;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.lineards.Hashing.OpenAddressingMap;
import algorithms.lineards.Hashing.Pair;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Optional;
import java.util.Random;
import java.util.Set;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class HashingTest {

    @Test
    void openAddressingMapMatchesHashMap() {
        Random random = new Random(101);
        OpenAddressingMap mine = new OpenAddressingMap();
        Map<Long, Long> reference = new HashMap<>();
        for (int step = 0; step < 100000; step++) {
            long key = random.nextInt(2000) - 1000;
            int op = random.nextInt(4);
            if (op < 2) {
                long value = random.nextLong();
                mine.put(key, value);
                reference.put(key, value);
            } else if (op == 2) {
                assertEquals(reference.remove(key) != null, mine.remove(key));
            } else {
                assertEquals(Optional.ofNullable(reference.get(key)), mine.get(key));
            }
            assertEquals(reference.size(), mine.size());
        }
        assertTrue(mine.capacity() >= 2 * mine.size());
    }

    @Test
    void identityHashCollapsesOnAdversarialKeys() {
        OpenAddressingMap naive = new OpenAddressingMap(false, 0);
        OpenAddressingMap safe = new OpenAddressingMap();
        int n = 2000;
        for (long i = 0; i < n; i++) {
            naive.put(i << 20, i);
            safe.put(i << 20, i);
        }
        assertTrue(naive.maxProbeLength() >= n / 2);
        assertTrue(safe.maxProbeLength() < 40);
        for (long i = 0; i < n; i++) {
            assertEquals(Optional.of(i), naive.get(i << 20));
            assertEquals(Optional.of(i), safe.get(i << 20));
        }
    }

    @Test
    void splitMixSpreadsConsecutiveKeys() {
        Set<Long> lowBits = new HashSet<>();
        for (long i = 0; i < 1000; i++) lowBits.add(Hashing.splitMix64(i) & 1023);
        assertTrue(lowBits.size() > 550);
    }

    @Test
    void twoSumWithAHashMap() {
        assertEquals(Optional.of(new Pair(0, 1)), Hashing.twoSumIndices(new long[] {2, 7, 11, 15}, 9));
        assertFalse(Hashing.twoSumIndices(new long[] {1, 2, 3}, 100).isPresent());
        assertTrue(Hashing.twoSumIndices(new long[] {3, 3}, 6).isPresent());
        Random random = new Random(102);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = random.longs(random.nextInt(12), -10, 11).toArray();
            long target = random.nextInt(41) - 20;
            boolean exists = false;
            for (int i = 0; i < a.length; i++)
                for (int j = i + 1; j < a.length; j++) exists |= a[i] + a[j] == target;
            Optional<Pair> result = Hashing.twoSumIndices(a, target);
            assertEquals(exists, result.isPresent());
            result.ifPresent(p -> assertTrue(p.i() < p.j() && a[p.i()] + a[p.j()] == target));
        }
    }

    @Test
    void longestConsecutiveRun() {
        assertEquals(4, Hashing.longestConsecutiveRun(new long[] {100, 4, 200, 1, 3, 2}));
        assertEquals(0, Hashing.longestConsecutiveRun(new long[0]));
        assertEquals(9, Hashing.longestConsecutiveRun(new long[] {0, 3, 7, 2, 5, 8, 4, 6, 0, 1}));
        Random random = new Random(103);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = random.longs(random.nextInt(15), 0, 30).toArray();
            TreeSet<Long> sorted = new TreeSet<>();
            for (long x : a) sorted.add(x);
            int best = 0;
            int run = 0;
            long previous = -100;
            for (long x : sorted) {
                run = x == previous + 1 ? run + 1 : 1;
                best = Math.max(best, run);
                previous = x;
            }
            assertEquals(best, Hashing.longestConsecutiveRun(a));
        }
    }
}
