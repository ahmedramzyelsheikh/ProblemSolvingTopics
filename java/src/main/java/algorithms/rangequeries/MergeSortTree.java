package algorithms.rangequeries;

import java.util.Arrays;

public final class MergeSortTree {

    private final int n;
    private final long[] sortedValues;
    private final long[][] nodes;

    public MergeSortTree(long[] values) {
        n = values.length;
        if (n == 0) throw new IllegalArgumentException("empty array");
        nodes = new long[4 * n][];
        build(1, 0, n, values);
        sortedValues = Arrays.stream(values).distinct().sorted().toArray();
    }

    public long countLess(int left, int right, long x) {
        check(left, right);
        return countLess(1, 0, n, left, right, x);
    }

    public long countIn(int left, int right, long low, long high) {
        return low >= high ? 0 : countLess(left, right, high) - countLess(left, right, low);
    }

    public long kth(int left, int right, int k) {
        check(left, right);
        if (k < 0 || k >= right - left) throw new IndexOutOfBoundsException("rank out of range");
        int lo = 0;
        int hi = sortedValues.length - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (countLess(left, right, sortedValues[mid] + 1) > k) hi = mid;
            else lo = mid + 1;
        }
        return sortedValues[lo];
    }

    private void check(int left, int right) {
        if (left < 0 || right > n || left > right) throw new IndexOutOfBoundsException("invalid range");
    }

    private void build(int v, int lo, int hi, long[] values) {
        if (hi - lo == 1) {
            nodes[v] = new long[] {values[lo]};
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, values);
        build(2 * v + 1, mid, hi, values);
        long[] a = nodes[2 * v];
        long[] b = nodes[2 * v + 1];
        long[] merged = new long[a.length + b.length];
        int i = 0;
        int j = 0;
        int k = 0;
        while (i < a.length && j < b.length) merged[k++] = a[i] <= b[j] ? a[i++] : b[j++];
        while (i < a.length) merged[k++] = a[i++];
        while (j < b.length) merged[k++] = b[j++];
        nodes[v] = merged;
    }

    private long countLess(int v, int lo, int hi, int left, int right, long x) {
        if (right <= lo || hi <= left) return 0;
        if (left <= lo && hi <= right) return lowerBound(nodes[v], x);
        int mid = (lo + hi) / 2;
        return countLess(2 * v, lo, mid, left, right, x) + countLess(2 * v + 1, mid, hi, left, right, x);
    }

    private static int lowerBound(long[] sorted, long x) {
        int lo = 0;
        int hi = sorted.length;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (sorted[mid] < x) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
}
