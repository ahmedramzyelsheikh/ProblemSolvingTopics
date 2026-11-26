package algorithms.rangequeries;

public final class OrderedMultiset {

    private final FenwickTree counts;
    private final int universe;
    private long size;

    public OrderedMultiset(int universe) {
        this.universe = universe;
        counts = new FenwickTree(universe);
    }

    public void insert(int value) {
        insert(value, 1);
    }

    public void insert(int value, int copies) {
        check(value);
        counts.add(value, copies);
        size += copies;
    }

    public boolean remove(int value) {
        check(value);
        if (count(value) == 0) return false;
        counts.add(value, -1);
        size--;
        return true;
    }

    public long count(int value) {
        check(value);
        return counts.rangeSum(value, value + 1);
    }

    public long countLess(int value) {
        if (value <= 0) return 0;
        if (value >= universe) return size;
        return counts.prefixSum(value);
    }

    public long countIn(int low, int high) {
        return low >= high ? 0 : countLess(high) - countLess(low);
    }

    public int kth(long k) {
        if (k < 0 || k >= size) throw new IndexOutOfBoundsException("rank out of range");
        return counts.lowerBound(k + 1);
    }

    public long size() {
        return size;
    }

    private void check(int value) {
        if (value < 0 || value >= universe) throw new IndexOutOfBoundsException("value outside the universe");
    }
}
