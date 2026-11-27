package algorithms.rangequeries;

public final class SegmentTreeBeats {

    private static final long NONE = Long.MAX_VALUE;
    private final int n;
    private final long[] sum;
    private final long[] max1;
    private final long[] max2;
    private final long[] maxCount;
    private final long[] min1;
    private final long[] min2;
    private final long[] minCount;
    private final long[] lazy;
    private final long[] length;

    public SegmentTreeBeats(long[] values) {
        n = values.length;
        if (n == 0) throw new IllegalArgumentException("empty array");
        int nodes = 4 * n;
        sum = new long[nodes];
        max1 = new long[nodes];
        max2 = new long[nodes];
        maxCount = new long[nodes];
        min1 = new long[nodes];
        min2 = new long[nodes];
        minCount = new long[nodes];
        lazy = new long[nodes];
        length = new long[nodes];
        build(1, 0, n, values);
    }

    public void chmin(int l, int r, long x) {
        check(l, r);
        chmin(1, 0, n, l, r, x);
    }

    public void chmax(int l, int r, long x) {
        check(l, r);
        chmax(1, 0, n, l, r, x);
    }

    public void add(int l, int r, long x) {
        check(l, r);
        add(1, 0, n, l, r, x);
    }

    public long sum(int l, int r) {
        check(l, r);
        return sum(1, 0, n, l, r);
    }

    public long max(int l, int r) {
        check(l, r);
        if (l == r) throw new IndexOutOfBoundsException("empty range");
        return max(1, 0, n, l, r);
    }

    public long min(int l, int r) {
        check(l, r);
        if (l == r) throw new IndexOutOfBoundsException("empty range");
        return min(1, 0, n, l, r);
    }

    private void check(int l, int r) {
        if (l < 0 || r > n || l > r) throw new IndexOutOfBoundsException("invalid range");
    }

    private void pull(int v) {
        int a = 2 * v;
        int b = 2 * v + 1;
        sum[v] = sum[a] + sum[b];
        if (max1[a] == max1[b]) {
            max1[v] = max1[a];
            max2[v] = Math.max(max2[a], max2[b]);
            maxCount[v] = maxCount[a] + maxCount[b];
        } else if (max1[a] > max1[b]) {
            max1[v] = max1[a];
            max2[v] = Math.max(max2[a], max1[b]);
            maxCount[v] = maxCount[a];
        } else {
            max1[v] = max1[b];
            max2[v] = Math.max(max1[a], max2[b]);
            maxCount[v] = maxCount[b];
        }
        if (min1[a] == min1[b]) {
            min1[v] = min1[a];
            min2[v] = Math.min(min2[a], min2[b]);
            minCount[v] = minCount[a] + minCount[b];
        } else if (min1[a] < min1[b]) {
            min1[v] = min1[a];
            min2[v] = Math.min(min2[a], min1[b]);
            minCount[v] = minCount[a];
        } else {
            min1[v] = min1[b];
            min2[v] = Math.min(min1[a], min2[b]);
            minCount[v] = minCount[b];
        }
    }

    private void build(int v, int lo, int hi, long[] values) {
        length[v] = hi - lo;
        if (hi - lo == 1) {
            sum[v] = max1[v] = min1[v] = values[lo];
            max2[v] = -NONE;
            min2[v] = NONE;
            maxCount[v] = minCount[v] = 1;
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, values);
        build(2 * v + 1, mid, hi, values);
        pull(v);
    }

    private void applyChmin(int v, long x) {
        if (max1[v] <= x) return;
        sum[v] += (x - max1[v]) * maxCount[v];
        if (max1[v] == min1[v]) {
            max1[v] = x;
            min1[v] = x;
        } else if (max1[v] == min2[v]) {
            max1[v] = x;
            min2[v] = x;
        } else {
            max1[v] = x;
        }
    }

    private void applyChmax(int v, long x) {
        if (min1[v] >= x) return;
        sum[v] += (x - min1[v]) * minCount[v];
        if (min1[v] == max1[v]) {
            min1[v] = x;
            max1[v] = x;
        } else if (min1[v] == max2[v]) {
            min1[v] = x;
            max2[v] = x;
        } else {
            min1[v] = x;
        }
    }

    private void applyAdd(int v, long x) {
        sum[v] += x * length[v];
        max1[v] += x;
        if (max2[v] != -NONE) max2[v] += x;
        min1[v] += x;
        if (min2[v] != NONE) min2[v] += x;
        lazy[v] += x;
    }

    private void push(int v) {
        if (lazy[v] != 0) {
            applyAdd(2 * v, lazy[v]);
            applyAdd(2 * v + 1, lazy[v]);
            lazy[v] = 0;
        }
        applyChmin(2 * v, max1[v]);
        applyChmin(2 * v + 1, max1[v]);
        applyChmax(2 * v, min1[v]);
        applyChmax(2 * v + 1, min1[v]);
    }

    private void chmin(int v, int lo, int hi, int l, int r, long x) {
        if (r <= lo || hi <= l || max1[v] <= x) return;
        if (l <= lo && hi <= r && max2[v] < x) {
            applyChmin(v, x);
            return;
        }
        push(v);
        int mid = (lo + hi) / 2;
        chmin(2 * v, lo, mid, l, r, x);
        chmin(2 * v + 1, mid, hi, l, r, x);
        pull(v);
    }

    private void chmax(int v, int lo, int hi, int l, int r, long x) {
        if (r <= lo || hi <= l || min1[v] >= x) return;
        if (l <= lo && hi <= r && min2[v] > x) {
            applyChmax(v, x);
            return;
        }
        push(v);
        int mid = (lo + hi) / 2;
        chmax(2 * v, lo, mid, l, r, x);
        chmax(2 * v + 1, mid, hi, l, r, x);
        pull(v);
    }

    private void add(int v, int lo, int hi, int l, int r, long x) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) {
            applyAdd(v, x);
            return;
        }
        push(v);
        int mid = (lo + hi) / 2;
        add(2 * v, lo, mid, l, r, x);
        add(2 * v + 1, mid, hi, l, r, x);
        pull(v);
    }

    private long sum(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return 0;
        if (l <= lo && hi <= r) return sum[v];
        push(v);
        int mid = (lo + hi) / 2;
        return sum(2 * v, lo, mid, l, r) + sum(2 * v + 1, mid, hi, l, r);
    }

    private long max(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return -NONE;
        if (l <= lo && hi <= r) return max1[v];
        push(v);
        int mid = (lo + hi) / 2;
        return Math.max(max(2 * v, lo, mid, l, r), max(2 * v + 1, mid, hi, l, r));
    }

    private long min(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return NONE;
        if (l <= lo && hi <= r) return min1[v];
        push(v);
        int mid = (lo + hi) / 2;
        return Math.min(min(2 * v, lo, mid, l, r), min(2 * v + 1, mid, hi, l, r));
    }
}
