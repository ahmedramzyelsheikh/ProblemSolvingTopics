package algorithms.interview;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;

import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class CachesTest {

    /** Brute-force cache: a list of entries with use counts and last-use times; eviction scans them all. */
    private static final class BruteCache {
        private static final class Entry {
            final int key;
            int value;
            long frequency = 1;
            long lastUse;

            Entry(int key, int value, long lastUse) {
                this.key = key;
                this.value = value;
                this.lastUse = lastUse;
            }
        }

        private final int capacity;
        private final boolean lfu;
        private final List<Entry> entries = new ArrayList<>();
        private long clock;

        BruteCache(int capacity, boolean lfu) {
            this.capacity = capacity;
            this.lfu = lfu;
        }

        int size() {
            return entries.size();
        }

        private Entry find(int key) {
            for (Entry e : entries) {
                if (e.key == key) return e;
            }
            return null;
        }

        Integer get(int key) {
            Entry e = find(key);
            if (e == null) return null;
            e.frequency++;
            e.lastUse = ++clock;
            return e.value;
        }

        void put(int key, int value) {
            if (capacity == 0) return;
            Entry e = find(key);
            if (e != null) {
                e.value = value;
                e.frequency++;
                e.lastUse = ++clock;
                return;
            }
            if (entries.size() == capacity) {
                Comparator<Entry> order = lfu
                        ? Comparator.<Entry>comparingLong(x -> x.frequency).thenComparingLong(x -> x.lastUse)
                        : Comparator.<Entry>comparingLong(x -> x.lastUse);
                entries.remove(entries.stream().min(order).orElseThrow());
            }
            entries.add(new Entry(key, value, ++clock));
        }
    }

    @Test
    void lruLeetCodeExample() {
        LruCache<Integer, Integer> cache = new LruCache<>(2);
        cache.put(1, 1);
        cache.put(2, 2);
        assertEquals(1, cache.get(1));
        cache.put(3, 3);
        assertNull(cache.get(2));
        cache.put(4, 4);
        assertNull(cache.get(1));
        assertEquals(3, cache.get(3));
        assertEquals(4, cache.get(4));
    }

    @Test
    void lruUpdateRefreshesAndZeroCapacityStoresNothing() {
        LruCache<Integer, Integer> cache = new LruCache<>(2);
        cache.put(1, 1);
        cache.put(2, 2);
        cache.put(1, 10);
        cache.put(3, 3);
        assertEquals(10, cache.get(1));
        assertNull(cache.get(2));
        assertEquals(2, cache.size());

        LruCache<Integer, Integer> empty = new LruCache<>(0);
        empty.put(1, 1);
        assertNull(empty.get(1));
        assertEquals(0, empty.size());
    }

    @Test
    void lfuLeetCodeExample() {
        LfuCache<Integer, Integer> cache = new LfuCache<>(2);
        cache.put(1, 1);
        cache.put(2, 2);
        assertEquals(1, cache.get(1));
        cache.put(3, 3);
        assertNull(cache.get(2));
        assertEquals(3, cache.get(3));
        cache.put(4, 4);
        assertNull(cache.get(1));
        assertEquals(3, cache.get(3));
        assertEquals(4, cache.get(4));
        assertEquals(3, cache.frequency(3));
        assertEquals(2, cache.frequency(4));
    }

    @Test
    void lruMatchesBruteForce() {
        compareWithBrute(false);
    }

    @Test
    void lfuMatchesBruteForce() {
        compareWithBrute(true);
    }

    private static void compareWithBrute(boolean lfu) {
        for (int seed = 1; seed <= 5; seed++) {
            Random rng = new Random(seed);
            for (int round = 0; round < 200; round++) {
                int capacity = rng.nextInt(6);
                LruCache<Integer, Integer> lru = new LruCache<>(capacity);
                LfuCache<Integer, Integer> lfuCache = new LfuCache<>(capacity);
                BruteCache brute = new BruteCache(capacity, lfu);
                int keys = 1 + rng.nextInt(10);
                for (int step = 0; step < 300; step++) {
                    int key = rng.nextInt(keys);
                    if (rng.nextBoolean()) {
                        assertEquals(brute.get(key), lfu ? lfuCache.get(key) : lru.get(key));
                    } else {
                        int value = rng.nextInt(1000);
                        if (lfu) lfuCache.put(key, value);
                        else lru.put(key, value);
                        brute.put(key, value);
                    }
                    assertEquals(brute.size(), lfu ? lfuCache.size() : lru.size());
                }
            }
        }
    }
}
