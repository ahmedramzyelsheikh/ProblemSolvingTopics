package algorithms.rangequeries;

import java.util.ArrayList;
import java.util.List;
import java.util.function.BinaryOperator;

public final class SparseTable<T> {

    private final BinaryOperator<T> op;
    private final List<List<T>> table = new ArrayList<>();

    public SparseTable(List<T> values, BinaryOperator<T> op) {
        this.op = op;
        int n = values.size();
        table.add(new ArrayList<>(values));
        for (int length = 2; length <= n; length <<= 1) {
            List<T> previous = table.get(table.size() - 1);
            List<T> level = new ArrayList<>(n - length + 1);
            for (int i = 0; i + length <= n; i++) level.add(op.apply(previous.get(i), previous.get(i + length / 2)));
            table.add(level);
        }
    }

    public T query(int left, int right) {
        if (left < 0 || right > table.get(0).size() || left >= right) throw new IndexOutOfBoundsException("empty or invalid range");
        int k = 31 - Integer.numberOfLeadingZeros(right - left);
        return op.apply(table.get(k).get(left), table.get(k).get(right - (1 << k)));
    }
}
