package algorithms.rangequeries;

public final class WaveletMatrix {

    private final int n;
    private final int bits;
    private final int[][] zerosBefore;
    private final int[] zeroCount;

    public WaveletMatrix(long[] input) {
        n = input.length;
        long[] values = input.clone();
        long largest = 0;
        for (long v : values) {
            if (v < 0) throw new IllegalArgumentException("values must be non-negative");
            largest = Math.max(largest, v);
        }
        int b = 1;
        while (b < 62 && (largest >> b) != 0) b++;
        bits = b;
        zerosBefore = new int[bits][];
        zeroCount = new int[bits];
        long[] next = new long[n];
        for (int level = bits - 1; level >= 0; level--) {
            int[] prefix = new int[n + 1];
            for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + (((values[i] >> level) & 1) == 0 ? 1 : 0);
            zerosBefore[level] = prefix;
            zeroCount[level] = prefix[n];
            int zeros = 0;
            int ones = prefix[n];
            for (long v : values) {
                if (((v >> level) & 1) == 0) next[zeros++] = v;
                else next[ones++] = v;
            }
            long[] swap = values;
            values = next;
            next = swap;
        }
    }

    public long access(int index) {
        if (index < 0 || index >= n) throw new IndexOutOfBoundsException("index out of range");
        long value = 0;
        int i = index;
        for (int level = bits - 1; level >= 0; level--) {
            int[] prefix = zerosBefore[level];
            if (prefix[i + 1] - prefix[i] == 1) {
                i = prefix[i];
            } else {
                value |= 1L << level;
                i = zeroCount[level] + (i - prefix[i]);
            }
        }
        return value;
    }

    public long kthSmallest(int left, int right, int k) {
        check(left, right);
        if (k < 0 || k >= right - left) throw new IndexOutOfBoundsException("rank out of range");
        long value = 0;
        int l = left;
        int r = right;
        for (int level = bits - 1; level >= 0; level--) {
            int[] prefix = zerosBefore[level];
            int zl = prefix[l];
            int zr = prefix[r];
            int zeros = zr - zl;
            if (k < zeros) {
                l = zl;
                r = zr;
            } else {
                k -= zeros;
                value |= 1L << level;
                l = zeroCount[level] + (l - zl);
                r = zeroCount[level] + (r - zr);
            }
        }
        return value;
    }

    public int countLess(int left, int right, long x) {
        check(left, right);
        if (x <= 0) return 0;
        if ((x >> bits) != 0) return right - left;
        int result = 0;
        int l = left;
        int r = right;
        for (int level = bits - 1; level >= 0; level--) {
            int[] prefix = zerosBefore[level];
            int zl = prefix[l];
            int zr = prefix[r];
            if (((x >> level) & 1) == 1) {
                result += zr - zl;
                l = zeroCount[level] + (l - zl);
                r = zeroCount[level] + (r - zr);
            } else {
                l = zl;
                r = zr;
            }
        }
        return result;
    }

    public int countIn(int left, int right, long low, long high) {
        return low >= high ? 0 : countLess(left, right, high) - countLess(left, right, low);
    }

    public int rank(long value, int right) {
        return countIn(0, right, value, value + 1);
    }

    private void check(int left, int right) {
        if (left < 0 || right > n || left > right) throw new IndexOutOfBoundsException("invalid range");
    }
}
