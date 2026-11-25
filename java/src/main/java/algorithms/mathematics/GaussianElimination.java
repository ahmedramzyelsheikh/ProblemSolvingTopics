package algorithms.mathematics;

import algorithms.numbertheory.ModularArithmetic;
import java.util.ArrayList;
import java.util.List;

public final class GaussianElimination {

    public enum SolutionKind { NONE, UNIQUE, INFINITE }

    public record LinearSystemResult(SolutionKind kind, long[] solution, int rank) {
    }

    private GaussianElimination() {
    }

    public static LinearSystemResult solveModSystem(long[][] a, long[] b, long p) {
        int rows = a.length;
        int cols = rows == 0 ? 0 : a[0].length;
        long[][] m = new long[rows][cols + 1];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) m[r][c] = Math.floorMod(a[r][c], p);
            m[r][cols] = Math.floorMod(b[r], p);
        }
        List<Integer> pivotColumnOfRow = new ArrayList<>();
        int row = 0;
        for (int col = 0; col < cols && row < rows; col++) {
            int pivot = row;
            while (pivot < rows && m[pivot][col] == 0) pivot++;
            if (pivot == rows) continue;
            long[] swap = m[pivot];
            m[pivot] = m[row];
            m[row] = swap;
            long inverse = ModularArithmetic.modInversePrime(m[row][col], p);
            for (int c = 0; c <= cols; c++) m[row][c] = m[row][c] * inverse % p;
            for (int r = 0; r < rows; r++) {
                if (r == row || m[r][col] == 0) continue;
                long factor = m[r][col];
                for (int c = col; c <= cols; c++) m[r][c] = Math.floorMod(m[r][c] - factor * m[row][c] % p, p);
            }
            pivotColumnOfRow.add(col);
            row++;
        }
        for (int r = row; r < rows; r++) {
            if (m[r][cols] != 0) return new LinearSystemResult(SolutionKind.NONE, new long[0], row);
        }
        long[] solution = new long[cols];
        for (int r = 0; r < row; r++) solution[pivotColumnOfRow.get(r)] = m[r][cols];
        return new LinearSystemResult(row == cols ? SolutionKind.UNIQUE : SolutionKind.INFINITE, solution, row);
    }

    public static double[] solveRealSystem(double[][] a, double[] b) {
        int n = a.length;
        double[][] m = new double[n][n + 1];
        for (int r = 0; r < n; r++) {
            if (a[r].length != n) throw new IllegalArgumentException("matrix must be square");
            System.arraycopy(a[r], 0, m[r], 0, n);
            m[r][n] = b[r];
        }
        for (int col = 0; col < n; col++) {
            int pivot = col;
            for (int r = col + 1; r < n; r++) {
                if (Math.abs(m[r][col]) > Math.abs(m[pivot][col])) pivot = r;
            }
            if (Math.abs(m[pivot][col]) < 1e-12) throw new ArithmeticException("matrix is singular");
            double[] swap = m[pivot];
            m[pivot] = m[col];
            m[col] = swap;
            for (int r = 0; r < n; r++) {
                if (r == col) continue;
                double factor = m[r][col] / m[col][col];
                for (int c = col; c <= n; c++) m[r][c] -= factor * m[col][c];
            }
        }
        double[] x = new double[n];
        for (int i = 0; i < n; i++) x[i] = m[i][n] / m[i][i];
        return x;
    }
}
