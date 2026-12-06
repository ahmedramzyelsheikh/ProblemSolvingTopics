package algorithms.advancedtechniques;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;

public final class Randomised {

    private Randomised() {
    }

    /** k-th smallest element (0-based) by randomised quickselect, expected O(n). */
    public static long quickselect(long[] input, int k, Random random) {
        long[] a = input.clone();
        int low = 0;
        int high = a.length;
        while (true) {
            long pivot = a[low + random.nextInt(high - low)];
            int lt = low;
            int i = low;
            int gt = high;
            while (i < gt) {
                if (a[i] < pivot) {
                    long t = a[lt];
                    a[lt++] = a[i];
                    a[i++] = t;
                } else if (a[i] > pivot) {
                    long t = a[--gt];
                    a[gt] = a[i];
                    a[i] = t;
                } else {
                    i++;
                }
            }
            if (k < lt) high = lt;
            else if (k >= gt) low = gt;
            else return pivot;
        }
    }

    /** Freivalds: is A·B = C (mod p)? Error probability ≤ 2^−rounds when the answer is "yes". */
    public static boolean freivalds(long[][] a, long[][] b, long[][] c, int rounds, Random random) {
        long p = 1_000_000_007L;
        int n = a.length;
        for (int round = 0; round < rounds; round++) {
            long[] x = new long[n];
            for (int i = 0; i < n; i++) x[i] = random.nextInt(2);
            if (!Arrays.equals(multiply(a, multiply(b, x, p), p), multiply(c, x, p))) return false;
        }
        return true;
    }

    private static long[] multiply(long[][] m, long[] v, long p) {
        long[] out = new long[v.length];
        for (int i = 0; i < v.length; i++) {
            for (int j = 0; j < v.length; j++) out[i] = (out[i] + m[i][j] % p * v[j]) % p;
        }
        return out;
    }

    /** Fisher–Yates: every permutation equally likely. */
    public static void shuffle(int[] a, Random random) {
        for (int i = a.length; i > 1; i--) {
            int j = random.nextInt(i);
            int t = a[i - 1];
            a[i - 1] = a[j];
            a[j] = t;
        }
    }

    /** Reservoir sampling: k items chosen uniformly from a stream of unknown length. */
    public static List<Integer> reservoirSample(int[] stream, int k, Random random) {
        List<Integer> sample = new ArrayList<>();
        for (int i = 0; i < stream.length; i++) {
            if (sample.size() < k) {
                sample.add(stream[i]);
            } else {
                int j = random.nextInt(i + 1);
                if (j < k) sample.set(j, stream[i]);
            }
        }
        return sample;
    }

    /** Random multiset hashing: random 64-bit keys per value, range hash = wrapping sum of keys. */
    public static final class RangeMultisetHash {
        private final Map<Integer, Long> keys = new HashMap<>();
        private final long[] prefix;
        private final long[] permutation;

        public RangeMultisetHash(int[] a, Random random) {
            prefix = new long[a.length + 1];
            for (int i = 0; i < a.length; i++) prefix[i + 1] = prefix[i] + key(a[i], random);
            permutation = new long[a.length + 1];
            for (int k = 1; k <= a.length; k++) permutation[k] = permutation[k - 1] + key(k, random);
        }

        /** Hash of a[l, r). */
        public long range(int l, int r) {
            return prefix[r] - prefix[l];
        }

        public boolean sameMultiset(int l1, int r1, int l2, int r2) {
            return r1 - l1 == r2 - l2 && range(l1, r1) == range(l2, r2);
        }

        /** Does a[l, r) contain each of 1 … (r − l) exactly once? */
        public boolean isPermutation(int l, int r) {
            return range(l, r) == permutation[r - l];
        }

        private long key(int value, Random random) {
            return keys.computeIfAbsent(value, v -> random.nextLong());
        }
    }
}
