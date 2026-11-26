package algorithms.rangequeries;

import java.util.ArrayList;
import java.util.List;
import java.util.function.BinaryOperator;

public final class DisjointSparseTable<T> {

    private final BinaryOperator<T> op;
    private final int size;
    private final List<T> data;
    private final List<List<T>> table = new ArrayList<>();

    public DisjointSparseTable(List<T> values, BinaryOperator<T> op) {
        this.op = op;
        size = values.size();
        int padded = 1;
        while (padded < size) padded <<= 1;
        int levels = 31 - Integer.numberOfLeadingZeros(padded);
        data = new ArrayList<>(values);
        while (data.size() < padded) data.add(values.get(values.size() - 1));
        for (int level = 0; level < levels; level++) {
            List<T> row = new ArrayList<>(data);
            int half = 1 << level;
            for (int mid = half; mid < padded; mid += 2 * half) {
                row.set(mid - 1, data.get(mid - 1));
                for (int i = mid - 2; i >= mid - half; i--) row.set(i, op.apply(data.get(i), row.get(i + 1)));
                row.set(mid, data.get(mid));
                for (int i = mid + 1; i < mid + half; i++) row.set(i, op.apply(row.get(i - 1), data.get(i)));
            }
            table.add(row);
        }
    }

    public T query(int left, int right) {
        if (left < 0 || right > size || left >= right) throw new IndexOutOfBoundsException("empty or invalid range");
        int r = right - 1;
        if (left == r) return data.get(left);
        int level = 31 - Integer.numberOfLeadingZeros(left ^ r);
        return op.apply(table.get(level).get(left), table.get(level).get(r));
    }
}
