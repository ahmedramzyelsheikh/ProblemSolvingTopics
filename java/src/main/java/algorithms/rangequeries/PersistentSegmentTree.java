package algorithms.rangequeries;

import java.util.Arrays;

public final class PersistentSegmentTree {

    private final int n;
    private long[] sum = new long[16];
    private int[] left = new int[16];
    private int[] right = new int[16];
    private int count = 1;

    public PersistentSegmentTree(int n) {
        if (n < 1) throw new IllegalArgumentException("need at least one position");
        this.n = n;
    }

    public int size() {
        return n;
    }

    public int nodeCount() {
        return count;
    }

    public int emptyVersion() {
        return 0;
    }

    public int build(long[] values) {
        if (values.length != n) throw new IllegalArgumentException("size mismatch");
        return build(0, n, values);
    }

    public int add(int root, int index, long delta) {
        check(index);
        return update(root, 0, n, index, delta, false);
    }

    public int set(int root, int index, long value) {
        check(index);
        return update(root, 0, n, index, value, true);
    }

    public long query(int root, int l, int r) {
        if (l < 0 || r > n || l > r) throw new IndexOutOfBoundsException("invalid range");
        return query(root, 0, n, l, r);
    }

    public int kthDifference(int older, int newer, long k) {
        int lo = 0;
        int hi = n;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            long leftCount = sum[left[newer]] - sum[left[older]];
            if (k < leftCount) {
                older = left[older];
                newer = left[newer];
                hi = mid;
            } else {
                k -= leftCount;
                older = right[older];
                newer = right[newer];
                lo = mid;
            }
        }
        return lo;
    }

    private void check(int index) {
        if (index < 0 || index >= n) throw new IndexOutOfBoundsException("index out of range");
    }

    private int create(long s, int l, int r) {
        if (count == sum.length) {
            sum = Arrays.copyOf(sum, 2 * count);
            left = Arrays.copyOf(left, 2 * count);
            right = Arrays.copyOf(right, 2 * count);
        }
        sum[count] = s;
        left[count] = l;
        right[count] = r;
        return count++;
    }

    private int build(int lo, int hi, long[] values) {
        if (hi - lo == 1) return create(values[lo], 0, 0);
        int mid = (lo + hi) / 2;
        int l = build(lo, mid, values);
        int r = build(mid, hi, values);
        return create(sum[l] + sum[r], l, r);
    }

    private int update(int node, int lo, int hi, int index, long value, boolean assign) {
        if (hi - lo == 1) return create(assign ? value : sum[node] + value, 0, 0);
        int mid = (lo + hi) / 2;
        int l = left[node];
        int r = right[node];
        if (index < mid) l = update(l, lo, mid, index, value, assign);
        else r = update(r, mid, hi, index, value, assign);
        return create(sum[l] + sum[r], l, r);
    }

    private long query(int node, int lo, int hi, int l, int r) {
        if (node == 0 || r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return sum[node];
        int mid = (lo + hi) / 2;
        return query(left[node], lo, mid, l, r) + query(right[node], mid, hi, l, r);
    }
}
