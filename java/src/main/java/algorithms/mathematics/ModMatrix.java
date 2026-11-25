package algorithms.mathematics;

import algorithms.numbertheory.ModularArithmetic;

public final class ModMatrix {

    private final int rows;
    private final int cols;
    private final long modulus;
    private final long[] data;

    public ModMatrix(int rows, int cols, long modulus) {
        if (modulus < 1) throw new IllegalArgumentException("modulus must be positive");
        this.rows = rows;
        this.cols = cols;
        this.modulus = modulus;
        this.data = new long[rows * cols];
    }

    public static ModMatrix identity(int n, long modulus) {
        ModMatrix m = new ModMatrix(n, n, modulus);
        for (int i = 0; i < n; i++) m.set(i, i, 1 % modulus);
        return m;
    }

    public int rows() {
        return rows;
    }

    public int cols() {
        return cols;
    }

    public long get(int r, int c) {
        return data[r * cols + c];
    }

    public void set(int r, int c, long value) {
        data[r * cols + c] = value;
    }

    public ModMatrix multiply(ModMatrix other) {
        if (cols != other.rows || modulus != other.modulus) throw new IllegalArgumentException("incompatible matrices");
        ModMatrix result = new ModMatrix(rows, other.cols, modulus);
        for (int i = 0; i < rows; i++) {
            for (int k = 0; k < cols; k++) {
                long a = get(i, k);
                if (a == 0) continue;
                for (int j = 0; j < other.cols; j++) {
                    result.set(i, j, (result.get(i, j) + ModularArithmetic.mulMod(a, other.get(k, j), modulus)) % modulus);
                }
            }
        }
        return result;
    }

    public ModMatrix power(long exponent) {
        if (rows != cols) throw new IllegalStateException("matrix must be square");
        if (exponent < 0) throw new IllegalArgumentException("exponent must be non-negative");
        ModMatrix result = identity(rows, modulus);
        ModMatrix base = this;
        while (exponent > 0) {
            if ((exponent & 1) == 1) result = result.multiply(base);
            base = base.multiply(base);
            exponent >>= 1;
        }
        return result;
    }

    public static long linearRecurrence(long[] coefficients, long[] initial, long n, long modulus) {
        int k = coefficients.length;
        if (k == 0 || initial.length != k) throw new IllegalArgumentException("need k coefficients and k initial values");
        if (n < k) return Math.floorMod(initial[(int) n], modulus);
        ModMatrix step = new ModMatrix(k, k, modulus);
        for (int j = 0; j < k; j++) step.set(0, j, Math.floorMod(coefficients[j], modulus));
        for (int i = 1; i < k; i++) step.set(i, i - 1, 1 % modulus);
        ModMatrix power = step.power(n - k + 1);
        long value = 0;
        for (int j = 0; j < k; j++) {
            value = (value + ModularArithmetic.mulMod(power.get(0, j), Math.floorMod(initial[k - 1 - j], modulus), modulus)) % modulus;
        }
        return value;
    }

    public static long fibonacci(long n, long modulus) {
        return linearRecurrence(new long[] {1, 1}, new long[] {0, 1}, n, modulus);
    }

    public static long countWalks(int[][] adjacency, int from, int to, long length, long modulus) {
        int n = adjacency.length;
        ModMatrix a = new ModMatrix(n, n, modulus);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) a.set(i, j, adjacency[i][j] % modulus);
        return a.power(length).get(from, to);
    }
}
