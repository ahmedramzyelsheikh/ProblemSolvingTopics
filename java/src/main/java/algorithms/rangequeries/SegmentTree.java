package algorithms.rangequeries;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.function.BinaryOperator;
import java.util.function.Predicate;

public final class SegmentTree<T> {

    private final int n;
    private final int size;
    private final T identity;
    private final BinaryOperator<T> op;
    private final List<T> tree;

    public SegmentTree(List<T> values, T identity, BinaryOperator<T> op) {
        n = values.size();
        this.identity = identity;
        this.op = op;
        int s = 1;
        while (s < n) s <<= 1;
        size = s;
        tree = new ArrayList<>(Collections.nCopies(2 * size, identity));
        for (int i = 0; i < n; i++) tree.set(size + i, values.get(i));
        for (int i = size - 1; i >= 1; i--) tree.set(i, op.apply(tree.get(2 * i), tree.get(2 * i + 1)));
    }

    public void set(int index, T value) {
        check(index);
        int i = size + index;
        tree.set(i, value);
        for (i /= 2; i >= 1; i /= 2) tree.set(i, op.apply(tree.get(2 * i), tree.get(2 * i + 1)));
    }

    public T get(int index) {
        check(index);
        return tree.get(size + index);
    }

    public T query(int left, int right) {
        if (left < 0 || right > n || left > right) throw new IndexOutOfBoundsException("invalid range");
        T resultLeft = identity;
        T resultRight = identity;
        for (int l = size + left, r = size + right; l < r; l /= 2, r /= 2) {
            if ((l & 1) == 1) resultLeft = op.apply(resultLeft, tree.get(l++));
            if ((r & 1) == 1) resultRight = op.apply(tree.get(--r), resultRight);
        }
        return op.apply(resultLeft, resultRight);
    }

    public int maxRight(int left, Predicate<T> good) {
        if (left < 0 || left > n) throw new IndexOutOfBoundsException("invalid start");
        if (left == n) return left;
        int l = size + left;
        T accumulated = identity;
        do {
            while (l % 2 == 0) l /= 2;
            if (!good.test(op.apply(accumulated, tree.get(l)))) {
                while (l < size) {
                    l *= 2;
                    if (good.test(op.apply(accumulated, tree.get(l)))) {
                        accumulated = op.apply(accumulated, tree.get(l));
                        l++;
                    }
                }
                return l - size;
            }
            accumulated = op.apply(accumulated, tree.get(l));
            l++;
        } while ((l & -l) != l);
        return n;
    }

    private void check(int index) {
        if (index < 0 || index >= n) throw new IndexOutOfBoundsException("index out of range");
    }
}
