package algorithms.coretechniques;

import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class PrefixSums {

    public record RangeAdd(int left, int right, long delta) {
    }

    public record RectAdd(int r1, int c1, int r2, int c2, long delta) {
    }

    public static final class PrefixSum {
        private final long[] prefix;

        public PrefixSum(long[] a) {
            prefix = new long[a.length + 1];
            for (int i = 0; i < a.length; i++) prefix[i + 1] = prefix[i] + a[i];
        }

        public int size() {
            return prefix.length - 1;
        }

        public long sum(int left, int right) {
            if (left < 0 || left > right || right >= size()) throw new IndexOutOfBoundsException("invalid range");
            return prefix[right + 1] - prefix[left];
        }
    }

    public static final class PrefixSum2D {
        private final long[][] prefix;
        private final int rows;
        private final int cols;

        public PrefixSum2D(long[][] grid) {
            rows = grid.length;
            cols = rows == 0 ? 0 : grid[0].length;
            prefix = new long[rows + 1][cols + 1];
            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++)
                    prefix[r + 1][c + 1] = grid[r][c] + prefix[r][c + 1] + prefix[r + 1][c] - prefix[r][c];
        }

        public long sum(int r1, int c1, int r2, int c2) {
            if (r1 < 0 || c1 < 0 || r1 > r2 || c1 > c2 || r2 >= rows || c2 >= cols) {
                throw new IndexOutOfBoundsException("invalid rectangle");
            }
            return prefix[r2 + 1][c2 + 1] - prefix[r1][c2 + 1] - prefix[r2 + 1][c1] + prefix[r1][c1];
        }
    }

    private PrefixSums() {
    }

    public static long[] applyRangeAdds(int n, List<RangeAdd> updates) {
        long[] difference = new long[n + 1];
        for (RangeAdd u : updates) {
            if (u.left() < 0 || u.left() > u.right() || u.right() >= n) throw new IndexOutOfBoundsException("invalid range");
            difference[u.left()] += u.delta();
            difference[u.right() + 1] -= u.delta();
        }
        long[] result = new long[n];
        long running = 0;
        for (int i = 0; i < n; i++) {
            running += difference[i];
            result[i] = running;
        }
        return result;
    }

    public static long[][] applyRectAdds(int rows, int cols, List<RectAdd> updates) {
        long[][] difference = new long[rows + 1][cols + 1];
        for (RectAdd u : updates) {
            if (u.r1() < 0 || u.c1() < 0 || u.r1() > u.r2() || u.c1() > u.c2() || u.r2() >= rows || u.c2() >= cols) {
                throw new IndexOutOfBoundsException("invalid rectangle");
            }
            difference[u.r1()][u.c1()] += u.delta();
            difference[u.r1()][u.c2() + 1] -= u.delta();
            difference[u.r2() + 1][u.c1()] -= u.delta();
            difference[u.r2() + 1][u.c2() + 1] += u.delta();
        }
        long[][] result = new long[rows][cols];
        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                long value = difference[r][c];
                if (r > 0) value += result[r - 1][c];
                if (c > 0) value += result[r][c - 1];
                if (r > 0 && c > 0) value -= result[r - 1][c - 1];
                result[r][c] = value;
            }
        }
        return result;
    }

    public static long countSubarraysWithSumAnySign(long[] a, long target) {
        Map<Long, Long> seen = new HashMap<>();
        seen.put(0L, 1L);
        long prefix = 0;
        long count = 0;
        for (long x : a) {
            prefix += x;
            count += seen.getOrDefault(prefix - target, 0L);
            seen.merge(prefix, 1L, Long::sum);
        }
        return count;
    }
}
