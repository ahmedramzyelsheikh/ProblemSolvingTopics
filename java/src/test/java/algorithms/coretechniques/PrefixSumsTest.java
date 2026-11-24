package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class PrefixSumsTest {

    @Test
    void oneDimensionalRangeSums() {
        PrefixSums.PrefixSum prefix = new PrefixSums.PrefixSum(new long[] {3, 2, 4, 5, 1, 1, 5, 3});
        assertEquals(12, prefix.sum(1, 4));
        assertEquals(24, prefix.sum(0, 7));
        assertEquals(1, prefix.sum(5, 5));
        assertThrows(IndexOutOfBoundsException.class, () -> prefix.sum(4, 3));
        assertThrows(IndexOutOfBoundsException.class, () -> prefix.sum(0, 8));
        Random random = new Random(10);
        for (int iteration = 0; iteration < 200; iteration++) {
            long[] b = new long[1 + random.nextInt(30)];
            for (int i = 0; i < b.length; i++) b[i] = random.nextInt(201) - 100;
            PrefixSums.PrefixSum p = new PrefixSums.PrefixSum(b);
            for (int l = 0; l < b.length; l++) {
                long sum = 0;
                for (int r = l; r < b.length; r++) {
                    sum += b[r];
                    assertEquals(sum, p.sum(l, r));
                }
            }
        }
    }

    @Test
    void twoDimensionalRectangleSums() {
        PrefixSums.PrefixSum2D prefix = new PrefixSums.PrefixSum2D(new long[][] {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
        assertEquals(45, prefix.sum(0, 0, 2, 2));
        assertEquals(28, prefix.sum(1, 1, 2, 2));
        assertEquals(16, prefix.sum(0, 1, 1, 2));
        assertThrows(IndexOutOfBoundsException.class, () -> prefix.sum(0, 0, 3, 0));
        Random random = new Random(11);
        for (int iteration = 0; iteration < 100; iteration++) {
            int rows = 1 + random.nextInt(7);
            int cols = 1 + random.nextInt(7);
            long[][] g = new long[rows][cols];
            for (long[] row : g)
                for (int c = 0; c < cols; c++) row[c] = random.nextInt(21) - 10;
            PrefixSums.PrefixSum2D p = new PrefixSums.PrefixSum2D(g);
            for (int r1 = 0; r1 < rows; r1++)
                for (int c1 = 0; c1 < cols; c1++)
                    for (int r2 = r1; r2 < rows; r2++)
                        for (int c2 = c1; c2 < cols; c2++) {
                            long sum = 0;
                            for (int r = r1; r <= r2; r++)
                                for (int c = c1; c <= c2; c++) sum += g[r][c];
                            assertEquals(sum, p.sum(r1, c1, r2, c2));
                        }
        }
    }

    @Test
    void differenceArrayAppliesRangeAdditions() {
        assertArrayEquals(new long[] {5, 7, 2, 1, -1}, PrefixSums.applyRangeAdds(5, List.of(
                new PrefixSums.RangeAdd(1, 3, 2), new PrefixSums.RangeAdd(0, 1, 5), new PrefixSums.RangeAdd(3, 4, -1))));
        assertThrows(IndexOutOfBoundsException.class,
                () -> PrefixSums.applyRangeAdds(3, List.of(new PrefixSums.RangeAdd(1, 3, 1))));
        Random random = new Random(12);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(20);
            List<PrefixSums.RangeAdd> updates = new ArrayList<>();
            long[] expected = new long[n];
            for (int u = random.nextInt(10); u > 0; u--) {
                int left = random.nextInt(n);
                int right = left + random.nextInt(n - left);
                long delta = random.nextInt(21) - 10;
                updates.add(new PrefixSums.RangeAdd(left, right, delta));
                for (int i = left; i <= right; i++) expected[i] += delta;
            }
            assertArrayEquals(expected, PrefixSums.applyRangeAdds(n, updates));
        }
    }

    @Test
    void twoDimensionalDifferenceArrayAppliesRectangleAdditions() {
        Random random = new Random(13);
        for (int iteration = 0; iteration < 200; iteration++) {
            int rows = 1 + random.nextInt(6);
            int cols = 1 + random.nextInt(6);
            List<PrefixSums.RectAdd> updates = new ArrayList<>();
            long[][] expected = new long[rows][cols];
            for (int u = random.nextInt(8); u > 0; u--) {
                int r1 = random.nextInt(rows);
                int r2 = r1 + random.nextInt(rows - r1);
                int c1 = random.nextInt(cols);
                int c2 = c1 + random.nextInt(cols - c1);
                long delta = random.nextInt(11) - 5;
                updates.add(new PrefixSums.RectAdd(r1, c1, r2, c2, delta));
                for (int r = r1; r <= r2; r++)
                    for (int c = c1; c <= c2; c++) expected[r][c] += delta;
            }
            assertArrayEquals(expected, PrefixSums.applyRectAdds(rows, cols, updates));
        }
    }

    @Test
    void countSubarraysWithSumAnySign() {
        assertEquals(2, PrefixSums.countSubarraysWithSumAnySign(new long[] {1, 1, 1}, 2));
        assertEquals(2, PrefixSums.countSubarraysWithSumAnySign(new long[] {2, -1, 3, 5, -2}, 7));
        assertEquals(6, PrefixSums.countSubarraysWithSumAnySign(new long[] {0, 0, 0}, 0));
        Random random = new Random(14);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = new long[random.nextInt(20)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(7) - 3;
            long target = random.nextInt(9) - 4;
            long expected = 0;
            for (int l = 0; l < a.length; l++) {
                long sum = 0;
                for (int r = l; r < a.length; r++) {
                    sum += a[r];
                    if (sum == target) expected++;
                }
            }
            assertEquals(expected, PrefixSums.countSubarraysWithSumAnySign(a, target));
        }
    }
}
