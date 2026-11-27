package algorithms.dp;

public final class SosDp {

    public record BitCounts(long[] subsets, long[] supersets, long[] intersecting) {
    }

    private SosDp() {
    }

    public static void sumOverSubsets(long[] f) {
        int bits = bitCount(f.length);
        for (int b = 0; b < bits; b++) {
            for (int mask = 0; mask < f.length; mask++) if ((mask >> b & 1) == 1) f[mask] += f[mask ^ 1 << b];
        }
    }

    public static void sumOverSupersets(long[] f) {
        int bits = bitCount(f.length);
        for (int b = 0; b < bits; b++) {
            for (int mask = 0; mask < f.length; mask++) if ((mask >> b & 1) == 0) f[mask] += f[mask | 1 << b];
        }
    }

    public static void subsetMobius(long[] f) {
        int bits = bitCount(f.length);
        for (int b = 0; b < bits; b++) {
            for (int mask = 0; mask < f.length; mask++) if ((mask >> b & 1) == 1) f[mask] -= f[mask ^ 1 << b];
        }
    }

    public static BitCounts bitProblem(int[] values, int bits) {
        int size = 1 << bits;
        long[] frequency = new long[size];
        for (int x : values) {
            if (x < 0 || x >= size) throw new IndexOutOfBoundsException("value does not fit in the bit width");
            frequency[x]++;
        }
        long[] below = frequency.clone();
        long[] above = frequency.clone();
        sumOverSubsets(below);
        sumOverSupersets(above);
        int n = values.length;
        long[] subsets = new long[n];
        long[] supersets = new long[n];
        long[] intersecting = new long[n];
        for (int i = 0; i < n; i++) {
            subsets[i] = below[values[i]];
            supersets[i] = above[values[i]];
            intersecting[i] = n - below[(size - 1) ^ values[i]];
        }
        return new BitCounts(subsets, supersets, intersecting);
    }

    private static int bitCount(int size) {
        if (size == 0 || (size & (size - 1)) != 0) throw new IllegalArgumentException("size must be a power of two");
        return Integer.numberOfTrailingZeros(size);
    }
}
