package algorithms.rangequeries;

public final class FenwickTree {

    private final long[] tree;

    public FenwickTree(int n) {
        tree = new long[n + 1];
    }

    public FenwickTree(long[] values) {
        tree = new long[values.length + 1];
        for (int i = 1; i < tree.length; i++) {
            tree[i] += values[i - 1];
            int parent = i + (i & -i);
            if (parent < tree.length) tree[parent] += tree[i];
        }
    }

    public int size() {
        return tree.length - 1;
    }

    public void add(int index, long delta) {
        if (index < 0 || index >= size()) throw new IndexOutOfBoundsException("index out of range");
        for (int i = index + 1; i < tree.length; i += i & -i) tree[i] += delta;
    }

    public long prefixSum(int count) {
        if (count < 0 || count > size()) throw new IndexOutOfBoundsException("prefix length out of range");
        long sum = 0;
        for (int i = count; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }

    public long rangeSum(int left, int right) {
        return prefixSum(right) - prefixSum(left);
    }

    public int lowerBound(long target) {
        if (target <= 0) return 0;
        int position = 0;
        int step = 1;
        while (step * 2 < tree.length) step *= 2;
        for (; step > 0; step /= 2) {
            if (position + step >= tree.length || tree[position + step] >= target) continue;
            position += step;
            target -= tree[position];
        }
        return position;
    }
}
