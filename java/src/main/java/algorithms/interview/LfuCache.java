package algorithms.interview;

import java.util.HashMap;
import java.util.LinkedHashSet;
import java.util.Map;

/**
 * Least-frequently-used cache, ties broken by least recent use, O(1) average per operation. Every frequency has a
 * bucket of keys in insertion order (a {@code LinkedHashSet}: oldest first, O(1) removal), and the smallest non-empty
 * frequency is tracked: a use moves the key from bucket f to bucket f + 1, and a new key resets the minimum to 1.
 * Null keys and values are not supported.
 */
public final class LfuCache<K, V> {

    private static final class Entry<V> {
        V value;
        long frequency = 1;

        Entry(V value) {
            this.value = value;
        }
    }

    private final int capacity;
    private final Map<K, Entry<V>> entries = new HashMap<>();
    private final Map<Long, LinkedHashSet<K>> buckets = new HashMap<>();
    private long minFrequency;

    public LfuCache(int capacity) {
        this.capacity = capacity;
    }

    public int size() {
        return entries.size();
    }

    /** The use count of key (0 if absent). */
    public long frequency(K key) {
        Entry<V> entry = entries.get(key);
        return entry == null ? 0 : entry.frequency;
    }

    /** The value for key (counting as a use), or null. */
    public V get(K key) {
        Entry<V> entry = entries.get(key);
        if (entry == null) return null;
        touch(key, entry);
        return entry.value;
    }

    /**
     * Inserts or updates key (an update counts as a use); a new key that does not fit evicts the least frequently used
     * entry, the least recently used among those.
     */
    public void put(K key, V value) {
        if (capacity == 0) return;
        Entry<V> entry = entries.get(key);
        if (entry != null) {
            entry.value = value;
            touch(key, entry);
            return;
        }
        if (entries.size() == capacity) {
            LinkedHashSet<K> victims = buckets.get(minFrequency);
            K victim = victims.iterator().next(); // the oldest key of the lowest frequency
            victims.remove(victim);
            if (victims.isEmpty()) buckets.remove(minFrequency);
            entries.remove(victim);
        }
        entries.put(key, new Entry<>(value));
        buckets.computeIfAbsent(1L, f -> new LinkedHashSet<>()).add(key);
        minFrequency = 1;
    }

    private void touch(K key, Entry<V> entry) {
        LinkedHashSet<K> bucket = buckets.get(entry.frequency);
        bucket.remove(key);
        if (bucket.isEmpty()) {
            buckets.remove(entry.frequency);
            if (minFrequency == entry.frequency) minFrequency++;
        }
        entry.frequency++;
        buckets.computeIfAbsent(entry.frequency, f -> new LinkedHashSet<>()).add(key);
    }
}
