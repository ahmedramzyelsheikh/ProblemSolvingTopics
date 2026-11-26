package algorithms.rangequeries;

public final class LazySegmentTree {

    public record Summary(long sum, long min, long max) {
    }

    private final int n;
    private final long[] sum;
    private final long[] min;
    private final long[] max;
    private final long[] length;
    private final long[] add;
    private final long[] assignValue;
    private final boolean[] hasAssign;

    public LazySegmentTree(long[] values) {
        n = values.length;
        int nodes = 4 * Math.max(n, 1);
        sum = new long[nodes];
        min = new long[nodes];
        max = new long[nodes];
        length = new long[nodes];
        add = new long[nodes];
        assignValue = new long[nodes];
        hasAssign = new boolean[nodes];
        if (n > 0) build(1, 0, n, values);
    }

    public void rangeAdd(int left, int right, long delta) {
        check(left, right);
        if (left < right) update(1, 0, n, left, right, false, 0, delta);
    }

    public void rangeAssign(int left, int right, long value) {
        check(left, right);
        if (left < right) update(1, 0, n, left, right, true, value, 0);
    }

    public Summary query(int left, int right) {
        check(left, right);
        if (left == right) throw new IndexOutOfBoundsException("empty range");
        return query(1, 0, n, left, right);
    }

    public long sum(int left, int right) {
        return query(left, right).sum();
    }

    public long min(int left, int right) {
        return query(left, right).min();
    }

    public long max(int left, int right) {
        return query(left, right).max();
    }

    private static Summary combine(Summary a, Summary b) {
        return new Summary(a.sum() + b.sum(), Math.min(a.min(), b.min()), Math.max(a.max(), b.max()));
    }

    private void check(int left, int right) {
        if (left < 0 || right > n || left > right) throw new IndexOutOfBoundsException("invalid range");
    }

    private void pull(int v) {
        sum[v] = sum[2 * v] + sum[2 * v + 1];
        min[v] = Math.min(min[2 * v], min[2 * v + 1]);
        max[v] = Math.max(max[2 * v], max[2 * v + 1]);
    }

    private void build(int v, int lo, int hi, long[] values) {
        length[v] = hi - lo;
        if (hi - lo == 1) {
            sum[v] = min[v] = max[v] = values[lo];
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, values);
        build(2 * v + 1, mid, hi, values);
        pull(v);
    }

    private void apply(int v, boolean assign, long value, long delta) {
        if (assign) {
            sum[v] = value * length[v];
            min[v] = value;
            max[v] = value;
            hasAssign[v] = true;
            assignValue[v] = value;
            add[v] = 0;
        }
        if (delta != 0) {
            sum[v] += delta * length[v];
            min[v] += delta;
            max[v] += delta;
            add[v] += delta;
        }
    }

    private void push(int v) {
        if (!hasAssign[v] && add[v] == 0) return;
        apply(2 * v, hasAssign[v], assignValue[v], add[v]);
        apply(2 * v + 1, hasAssign[v], assignValue[v], add[v]);
        hasAssign[v] = false;
        add[v] = 0;
    }

    private void update(int v, int lo, int hi, int left, int right, boolean assign, long value, long delta) {
        if (right <= lo || hi <= left) return;
        if (left <= lo && hi <= right) {
            apply(v, assign, value, delta);
            return;
        }
        push(v);
        int mid = (lo + hi) / 2;
        update(2 * v, lo, mid, left, right, assign, value, delta);
        update(2 * v + 1, mid, hi, left, right, assign, value, delta);
        pull(v);
    }

    private Summary query(int v, int lo, int hi, int left, int right) {
        if (left <= lo && hi <= right) return new Summary(sum[v], min[v], max[v]);
        push(v);
        int mid = (lo + hi) / 2;
        if (right <= mid) return query(2 * v, lo, mid, left, right);
        if (left >= mid) return query(2 * v + 1, mid, hi, left, right);
        return combine(query(2 * v, lo, mid, left, right), query(2 * v + 1, mid, hi, left, right));
    }
}
