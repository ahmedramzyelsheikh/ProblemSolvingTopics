package algorithms.lineards;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class DynamicArray<T> {

    private Object[] data = new Object[0];
    private int size;
    private long totalMoves;

    public int size() {
        return size;
    }

    public int capacity() {
        return data.length;
    }

    public long totalMoves() {
        return totalMoves;
    }

    @SuppressWarnings("unchecked")
    public T get(int index) {
        checkIndex(index);
        return (T) data[index];
    }

    public void set(int index, T value) {
        checkIndex(index);
        data[index] = value;
    }

    public void reserve(int wanted) {
        if (wanted <= data.length) return;
        data = Arrays.copyOf(data, wanted);
        totalMoves += size;
    }

    public void add(T value) {
        if (size == data.length) reserve(data.length == 0 ? 1 : data.length * 2);
        data[size++] = value;
    }

    public void removeLast() {
        if (size == 0) throw new IllegalStateException("empty array");
        data[--size] = null;
    }

    public void insert(int index, T value) {
        if (index < 0 || index > size) throw new IndexOutOfBoundsException(index);
        if (size == data.length) reserve(data.length == 0 ? 1 : data.length * 2);
        System.arraycopy(data, index, data, index + 1, size - index);
        data[index] = value;
        size++;
    }

    public void removeAt(int index) {
        checkIndex(index);
        System.arraycopy(data, index + 1, data, index, size - index - 1);
        data[--size] = null;
    }

    private void checkIndex(int index) {
        if (index < 0 || index >= size) throw new IndexOutOfBoundsException(index);
    }

    public static void rotateLeft(long[] a, int k) {
        if (a.length == 0) return;
        k %= a.length;
        reverse(a, 0, k - 1);
        reverse(a, k, a.length - 1);
        reverse(a, 0, a.length - 1);
    }

    private static void reverse(long[] a, int from, int to) {
        for (; from < to; from++, to--) {
            long t = a[from];
            a[from] = a[to];
            a[to] = t;
        }
    }

    public static List<Long> spiralOrder(long[][] matrix) {
        List<Long> result = new ArrayList<>();
        if (matrix.length == 0 || matrix[0].length == 0) return result;
        int top = 0;
        int bottom = matrix.length - 1;
        int left = 0;
        int right = matrix[0].length - 1;
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; c++) result.add(matrix[top][c]);
            for (int r = top + 1; r <= bottom; r++) result.add(matrix[r][right]);
            if (top < bottom) for (int c = right - 1; c >= left; c--) result.add(matrix[bottom][c]);
            if (left < right) for (int r = bottom - 1; r > top; r--) result.add(matrix[r][left]);
            top++;
            bottom--;
            left++;
            right--;
        }
        return result;
    }
}
