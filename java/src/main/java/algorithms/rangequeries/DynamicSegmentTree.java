package algorithms.rangequeries;

import java.util.Arrays;

public final class DynamicSegmentTree {

    private final long low;
    private final long high;
    private long[] sum = new long[16];
    private int[] left = new int[16];
    private int[] right = new int[16];
    private int count = 1;
    private int[] path = new int[70];

    public DynamicSegmentTree(long low, long high) {
        if (low >= high) throw new IllegalArgumentException("empty coordinate range");
        this.low = low;
        this.high = high;
        left[0] = -1;
        right[0] = -1;
    }

    public int nodeCount() {
        return count;
    }

    public void add(long position, long delta) {
        if (position < low || position >= high) throw new IndexOutOfBoundsException("position out of range");
        int node = 0;
        long lo = low;
        long hi = high;
        int length = 0;
        while (true) {
            path[length++] = node;
            if (hi - lo == 1) break;
            long mid = lo + (hi - lo) / 2;
            boolean goLeft = position < mid;
            int child = goLeft ? left[node] : right[node];
            if (child < 0) {
                child = create();
                if (goLeft) left[node] = child;
                else right[node] = child;
            }
            node = child;
            if (goLeft) hi = mid;
            else lo = mid;
        }
        for (int i = 0; i < length; i++) sum[path[i]] += delta;
    }

    public long query(long l, long r) {
        if (l < low || r > high || l > r) throw new IndexOutOfBoundsException("invalid range");
        return query(0, low, high, l, r);
    }

    public long lowerBound(long target) {
        if (target <= 0) return low;
        if (sum[0] < target) return high;
        int node = 0;
        long lo = low;
        long hi = high;
        while (hi - lo > 1) {
            long mid = lo + (hi - lo) / 2;
            int l = left[node];
            long leftSum = l < 0 ? 0 : sum[l];
            if (target <= leftSum) {
                node = l;
                hi = mid;
            } else {
                target -= leftSum;
                node = right[node];
                lo = mid;
            }
        }
        return lo;
    }

    private int create() {
        if (count == sum.length) {
            sum = Arrays.copyOf(sum, 2 * count);
            left = Arrays.copyOf(left, 2 * count);
            right = Arrays.copyOf(right, 2 * count);
        }
        sum[count] = 0;
        left[count] = -1;
        right[count] = -1;
        return count++;
    }

    private long query(int node, long lo, long hi, long l, long r) {
        if (node < 0 || r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return sum[node];
        long mid = lo + (hi - lo) / 2;
        return query(left[node], lo, mid, l, r) + query(right[node], mid, hi, l, r);
    }
}
