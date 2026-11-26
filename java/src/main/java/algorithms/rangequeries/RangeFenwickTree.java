package algorithms.rangequeries;

public final class RangeFenwickTree {

    private final FenwickTree base;
    private final FenwickTree slope;
    private final int n;

    public RangeFenwickTree(int n) {
        this.n = n;
        base = new FenwickTree(n);
        slope = new FenwickTree(n);
    }

    public void rangeAdd(int left, int right, long delta) {
        if (left < 0 || right > n || left > right) throw new IndexOutOfBoundsException("invalid range");
        point(left, delta);
        point(right, -delta);
    }

    public long prefixSum(int count) {
        return slope.prefixSum(count) * count + base.prefixSum(count);
    }

    public long rangeSum(int left, int right) {
        return prefixSum(right) - prefixSum(left);
    }

    public long pointValue(int index) {
        return rangeSum(index, index + 1);
    }

    private void point(int index, long delta) {
        if (index >= n) return;
        slope.add(index, delta);
        base.add(index, -delta * index);
    }
}
