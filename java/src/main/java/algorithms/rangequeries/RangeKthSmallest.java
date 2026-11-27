package algorithms.rangequeries;

import java.util.Arrays;

public final class RangeKthSmallest {

    private final long[] sorted;
    private final PersistentSegmentTree tree;
    private final int[] roots;

    public RangeKthSmallest(long[] values) {
        sorted = Arrays.stream(values).distinct().sorted().toArray();
        tree = new PersistentSegmentTree(Math.max(1, values.length));
        roots = new int[values.length + 1];
        roots[0] = tree.emptyVersion();
        for (int i = 0; i < values.length; i++) roots[i + 1] = tree.add(roots[i], Arrays.binarySearch(sorted, values[i]), 1);
    }

    public long kth(int left, int right, int k) {
        check(left, right);
        if (k < 0 || k >= right - left) throw new IndexOutOfBoundsException("rank out of range");
        return sorted[tree.kthDifference(roots[left], roots[right], k)];
    }

    public long countLess(int left, int right, long x) {
        check(left, right);
        int position = Arrays.binarySearch(sorted, x);
        int id = position < 0 ? -position - 1 : position;
        if (id == 0) return 0;
        return tree.query(roots[right], 0, id) - tree.query(roots[left], 0, id);
    }

    private void check(int left, int right) {
        if (left < 0 || right >= roots.length || left > right) throw new IndexOutOfBoundsException("invalid range");
    }
}
