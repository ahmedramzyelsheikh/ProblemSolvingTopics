package algorithms.lineards;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DynamicArrayTest {

    @Test
    void behavesLikeArrayListUnderRandomOperations() {
        Random random = new Random(71);
        DynamicArray<Long> mine = new DynamicArray<>();
        List<Long> reference = new ArrayList<>();
        for (int step = 0; step < 20000; step++) {
            int op = random.nextInt(10);
            if (op < 5 || reference.isEmpty()) {
                long value = random.nextInt(1000);
                mine.add(value);
                reference.add(value);
            } else if (op < 7) {
                mine.removeLast();
                reference.removeLast();
            } else if (op < 8) {
                int index = random.nextInt(reference.size() + 1);
                mine.insert(index, -1L);
                reference.add(index, -1L);
            } else {
                int index = random.nextInt(reference.size());
                mine.removeAt(index);
                reference.remove(index);
            }
            assertEquals(reference.size(), mine.size());
        }
        for (int i = 0; i < reference.size(); i++) assertEquals(reference.get(i), mine.get(i));
    }

    @Test
    void doublingMakesAddAmortisedConstant() {
        DynamicArray<Integer> a = new DynamicArray<>();
        int n = 1_000_000;
        for (int i = 0; i < n; i++) a.add(i);
        assertEquals(1 << 20, a.capacity());
        assertTrue(a.totalMoves() < 2L * n);
        assertEquals(n - 1, a.get(n - 1));
    }

    @Test
    void boundsAreChecked() {
        DynamicArray<String> a = new DynamicArray<>();
        assertThrows(IllegalStateException.class, a::removeLast);
        assertThrows(IndexOutOfBoundsException.class, () -> a.get(0));
        a.add("x");
        assertThrows(IndexOutOfBoundsException.class, () -> a.insert(5, "y"));
        assertThrows(IndexOutOfBoundsException.class, () -> a.removeAt(1));
        a.reserve(100);
        assertEquals(100, a.capacity());
        assertEquals("x", a.get(0));
    }

    @Test
    void rotateLeftByReversals() {
        long[] a = {1, 2, 3, 4, 5, 6, 7};
        DynamicArray.rotateLeft(a, 3);
        assertArrayEquals(new long[] {4, 5, 6, 7, 1, 2, 3}, a);
        DynamicArray.rotateLeft(a, 11);
        assertArrayEquals(new long[] {1, 2, 3, 4, 5, 6, 7}, a);
        long[] empty = {};
        DynamicArray.rotateLeft(empty, 3);
        assertEquals(0, empty.length);
    }

    @Test
    void spiralOrder() {
        assertEquals(List.of(1L, 2L, 3L, 6L, 9L, 8L, 7L, 4L, 5L), DynamicArray.spiralOrder(new long[][] {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}));
        assertEquals(List.of(1L, 2L, 3L, 4L, 8L, 12L, 11L, 10L, 9L, 5L, 6L, 7L),
                DynamicArray.spiralOrder(new long[][] {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}}));
        assertEquals(List.of(1L, 2L, 3L), DynamicArray.spiralOrder(new long[][] {{1}, {2}, {3}}));
        assertTrue(DynamicArray.spiralOrder(new long[0][0]).isEmpty());
        for (int rows = 1; rows <= 6; rows++) {
            for (int cols = 1; cols <= 6; cols++) {
                long[][] m = new long[rows][cols];
                for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) m[r][c] = (long) r * cols + c;
                List<Long> order = new ArrayList<>(DynamicArray.spiralOrder(m));
                order.sort(null);
                for (int k = 0; k < order.size(); k++) assertEquals(k, order.get(k));
                assertEquals(rows * cols, order.size());
            }
        }
    }
}
