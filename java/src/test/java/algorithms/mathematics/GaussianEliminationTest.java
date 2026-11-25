package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.mathematics.GaussianElimination.SolutionKind;
import java.util.Random;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class GaussianEliminationTest {

    @Test
    void modularSystemsMatchEnumeration() {
        var unique = GaussianElimination.solveModSystem(new long[][] {{1, 1}, {1, 6}}, new long[] {3, 1}, 7);
        assertEquals(SolutionKind.UNIQUE, unique.kind());
        assertArrayEquals(new long[] {2, 1}, unique.solution());
        assertEquals(SolutionKind.NONE, GaussianElimination.solveModSystem(new long[][] {{1, 1}, {2, 2}}, new long[] {1, 3}, 7).kind());
        var infinite = GaussianElimination.solveModSystem(new long[][] {{1, 1}, {2, 2}}, new long[] {1, 2}, 7);
        assertEquals(SolutionKind.INFINITE, infinite.kind());
        assertEquals(1, infinite.rank());
        Random random = new Random(181);
        for (int iteration = 0; iteration < 300; iteration++) {
            int rows = 1 + random.nextInt(3);
            int cols = 1 + random.nextInt(3);
            long[][] a = new long[rows][cols];
            long[] b = new long[rows];
            for (long[] row : a)
                for (int c = 0; c < cols; c++) row[c] = random.nextInt(5);
            for (int r = 0; r < rows; r++) b[r] = random.nextInt(5);
            long solutions = 0;
            int total = (int) Math.pow(5, cols);
            for (int code = 0; code < total; code++) {
                long[] x = new long[cols];
                int rest = code;
                for (int c = 0; c < cols; c++) {
                    x[c] = rest % 5;
                    rest /= 5;
                }
                if (satisfies(a, b, x)) solutions++;
            }
            var result = GaussianElimination.solveModSystem(a, b, 5);
            SolutionKind expected = solutions == 0 ? SolutionKind.NONE : solutions == 1 ? SolutionKind.UNIQUE : SolutionKind.INFINITE;
            assertEquals(expected, result.kind());
            if (solutions == 0) continue;
            assertEquals(solutions, (long) Math.pow(5, cols - result.rank()));
            assertTrue(satisfies(a, b, result.solution()));
        }
    }

    @Test
    void realSystemWithPartialPivoting() {
        double[] x = GaussianElimination.solveRealSystem(new double[][] {{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}}, new double[] {8, -11, -3});
        assertEquals(2, x[0], 1e-9);
        assertEquals(3, x[1], 1e-9);
        assertEquals(-1, x[2], 1e-9);
        assertThrows(ArithmeticException.class, () -> GaussianElimination.solveRealSystem(new double[][] {{1, 2}, {2, 4}}, new double[] {1, 2}));
    }

    @Test
    void xorBasisMatchesSubsetEnumeration() {
        XorBasis basis = new XorBasis();
        assertTrue(basis.insert(5));
        assertTrue(basis.insert(3));
        assertFalse(basis.insert(6));
        assertEquals(2, basis.size());
        assertEquals(6, basis.maxXor());
        assertTrue(basis.contains(0));
        assertTrue(basis.contains(6));
        assertFalse(basis.contains(1));
        Random random = new Random(182);
        for (int iteration = 0; iteration < 200; iteration++) {
            long[] values = new long[random.nextInt(10)];
            for (int i = 0; i < values.length; i++) values[i] = random.nextInt(64);
            XorBasis b = new XorBasis();
            for (long v : values) b.insert(v);
            TreeSet<Long> reachable = new TreeSet<>();
            for (int mask = 0; mask < 1 << values.length; mask++) {
                long x = 0;
                for (int i = 0; i < values.length; i++)
                    if ((mask >> i & 1) == 1) x ^= values[i];
                reachable.add(x);
            }
            assertEquals(1 << b.size(), reachable.size());
            assertEquals(reachable.last(), b.maxXor());
            for (long x = 0; x < 64; x++) assertEquals(reachable.contains(x), b.contains(x));
        }
        XorBasis high = new XorBasis();
        high.insert(Long.MIN_VALUE);
        high.insert(1);
        assertEquals(Long.MIN_VALUE | 1, high.maxXor());
    }

    private static boolean satisfies(long[][] a, long[] b, long[] x) {
        for (int r = 0; r < a.length; r++) {
            long sum = 0;
            for (int c = 0; c < x.length; c++) sum += a[r][c] * x[c];
            if (sum % 5 != b[r]) return false;
        }
        return true;
    }
}
