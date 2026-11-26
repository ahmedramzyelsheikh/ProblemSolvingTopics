package algorithms.rangequeries;

public final class SqrtDecomposition {

    private final long[] values;
    private final int block;
    private final long[] sum;
    private final long[] min;
    private final long[] lazy;

    public SqrtDecomposition(long[] values) {
        this(values, 0);
    }

    public SqrtDecomposition(long[] values, int blockSize) {
        this.values = values.clone();
        block = blockSize > 0 ? blockSize : Math.max(1, (int) Math.sqrt(values.length));
        int blocks = (values.length + block - 1) / block;
        sum = new long[blocks];
        min = new long[blocks];
        lazy = new long[blocks];
        for (int b = 0; b < blocks; b++) rebuild(b);
    }

    public int blockSize() {
        return block;
    }

    public void rangeAdd(int left, int right, long delta) {
        check(left, right);
        if (left == right) return;
        int first = left / block;
        int last = (right - 1) / block;
        if (first == last) {
            for (int i = left; i < right; i++) values[i] += delta;
            rebuild(first);
            return;
        }
        for (int i = left; i < (first + 1) * block; i++) values[i] += delta;
        rebuild(first);
        for (int b = first + 1; b < last; b++) lazy[b] += delta;
        for (int i = last * block; i < right; i++) values[i] += delta;
        rebuild(last);
    }

    public long rangeSum(int left, int right) {
        check(left, right);
        long total = 0;
        int l = left;
        while (l < right && l % block != 0) total += value(l++);
        while (l + block <= right) {
            int b = l / block;
            total += sum[b] + lazy[b] * block;
            l += block;
        }
        while (l < right) total += value(l++);
        return total;
    }

    public long rangeMin(int left, int right) {
        check(left, right);
        if (left == right) throw new IndexOutOfBoundsException("empty range");
        long best = Long.MAX_VALUE;
        int l = left;
        while (l < right && l % block != 0) best = Math.min(best, value(l++));
        while (l + block <= right) {
            int b = l / block;
            best = Math.min(best, min[b] + lazy[b]);
            l += block;
        }
        while (l < right) best = Math.min(best, value(l++));
        return best;
    }

    private long value(int i) {
        return values[i] + lazy[i / block];
    }

    private void rebuild(int b) {
        int begin = b * block;
        int end = Math.min(values.length, begin + block);
        sum[b] = 0;
        min[b] = Long.MAX_VALUE;
        for (int i = begin; i < end; i++) {
            sum[b] += values[i];
            min[b] = Math.min(min[b], values[i]);
        }
    }

    private void check(int left, int right) {
        if (left < 0 || right > values.length || left > right) throw new IndexOutOfBoundsException("invalid range");
    }
}
