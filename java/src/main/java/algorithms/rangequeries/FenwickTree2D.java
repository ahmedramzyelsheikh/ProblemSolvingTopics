package algorithms.rangequeries;

public final class FenwickTree2D {

    private final int rows;
    private final int cols;
    private final long[][] tree;

    public FenwickTree2D(int rows, int cols) {
        this.rows = rows;
        this.cols = cols;
        tree = new long[rows + 1][cols + 1];
    }

    public void add(int row, int col, long delta) {
        if (row < 0 || row >= rows || col < 0 || col >= cols) throw new IndexOutOfBoundsException("cell out of range");
        for (int r = row + 1; r <= rows; r += r & -r)
            for (int c = col + 1; c <= cols; c += c & -c) tree[r][c] += delta;
    }

    public long prefixSum(int rowCount, int colCount) {
        long sum = 0;
        for (int r = rowCount; r > 0; r -= r & -r)
            for (int c = colCount; c > 0; c -= c & -c) sum += tree[r][c];
        return sum;
    }

    public long rectangleSum(int row1, int col1, int row2, int col2) {
        return prefixSum(row2, col2) - prefixSum(row1, col2) - prefixSum(row2, col1) + prefixSum(row1, col1);
    }
}
