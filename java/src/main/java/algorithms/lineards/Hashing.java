package algorithms.lineards;

import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Optional;
import java.util.Set;

public final class Hashing {

    public record Pair(int i, int j) {
    }

    private Hashing() {
    }

    public static long splitMix64(long x) {
        x += 0x9E3779B97F4A7C15L;
        x = (x ^ (x >>> 30)) * 0xBF58476D1CE4E5B9L;
        x = (x ^ (x >>> 27)) * 0x94D049BB133111EBL;
        return x ^ (x >>> 31);
    }

    public static Optional<Pair> twoSumIndices(long[] a, long target) {
        Map<Long, Integer> seen = new HashMap<>();
        for (int j = 0; j < a.length; j++) {
            Integer i = seen.get(target - a[j]);
            if (i != null) return Optional.of(new Pair(i, j));
            seen.putIfAbsent(a[j], j);
        }
        return Optional.empty();
    }

    public static int longestConsecutiveRun(long[] a) {
        Set<Long> values = new HashSet<>();
        for (long x : a) values.add(x);
        int best = 0;
        for (long x : values) {
            if (values.contains(x - 1)) continue;
            int length = 1;
            while (values.contains(x + length)) length++;
            best = Math.max(best, length);
        }
        return best;
    }

    public static final class OpenAddressingMap {
        private static final byte EMPTY = 0;
        private static final byte FULL = 1;
        private static final byte DELETED = 2;

        private final boolean randomized;
        private final long seed;
        private byte[] states = new byte[8];
        private long[] keys = new long[8];
        private long[] values = new long[8];
        private int size;
        private int used;
        private int maxProbeLength;

        public OpenAddressingMap() {
            this(true, 0x2545F4914F6CDD1DL);
        }

        public OpenAddressingMap(boolean randomized, long seed) {
            this.randomized = randomized;
            this.seed = seed;
        }

        public int size() {
            return size;
        }

        public int capacity() {
            return states.length;
        }

        public int maxProbeLength() {
            return maxProbeLength;
        }

        public void put(long key, long value) {
            if (2 * (used + 1) > states.length) rehash(size + 1 > states.length / 4 ? states.length * 2 : states.length);
            int index = home(key);
            int firstTombstone = -1;
            for (int probe = 0; ; probe++, index = (index + 1) & mask()) {
                if (states[index] == EMPTY) {
                    int target = firstTombstone >= 0 ? firstTombstone : index;
                    if (firstTombstone < 0) used++;
                    states[target] = FULL;
                    keys[target] = key;
                    values[target] = value;
                    size++;
                    maxProbeLength = Math.max(maxProbeLength, probe + 1);
                    return;
                }
                if (states[index] == DELETED) {
                    if (firstTombstone < 0) firstTombstone = index;
                } else if (keys[index] == key) {
                    values[index] = value;
                    return;
                }
            }
        }

        public Optional<Long> get(long key) {
            int index = find(key);
            return index < 0 ? Optional.empty() : Optional.of(values[index]);
        }

        public boolean containsKey(long key) {
            return find(key) >= 0;
        }

        public boolean remove(long key) {
            int index = find(key);
            if (index < 0) return false;
            states[index] = DELETED;
            size--;
            return true;
        }

        private int mask() {
            return states.length - 1;
        }

        private int home(long key) {
            return (int) ((randomized ? splitMix64(key + seed) : key) & mask());
        }

        private int find(long key) {
            int index = home(key);
            for (int probe = 0; probe < states.length; probe++, index = (index + 1) & mask()) {
                if (states[index] == EMPTY) return -1;
                if (states[index] == FULL && keys[index] == key) return index;
            }
            return -1;
        }

        private void rehash(int capacity) {
            byte[] oldStates = states;
            long[] oldKeys = keys;
            long[] oldValues = values;
            states = new byte[capacity];
            keys = new long[capacity];
            values = new long[capacity];
            size = 0;
            used = 0;
            maxProbeLength = 0;
            for (int i = 0; i < oldStates.length; i++) {
                if (oldStates[i] == FULL) put(oldKeys[i], oldValues[i]);
            }
        }
    }
}
