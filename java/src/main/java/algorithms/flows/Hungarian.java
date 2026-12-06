package algorithms.flows;

import java.util.Arrays;

public final class Hungarian {

    private static final long INFINITY = Long.MAX_VALUE / 4;

    /** Total cost (or weight) and the column of every row. */
    public record Result(long value, int[] assignment) {
    }

    private Hungarian() {
    }

    /**
     * Kuhn–Munkres with potentials for an n × m cost matrix with n ≤ m: every row gets a distinct column, minimum total
     * cost, O(n²m).
     */
    public static Result solve(long[][] cost) {
        int n = cost.length;
        if (n == 0) return new Result(0, new int[0]);
        int m = cost[0].length;
        long[] u = new long[n + 1];
        long[] v = new long[m + 1];
        int[] owner = new int[m + 1];
        int[] way = new int[m + 1];
        for (int row = 1; row <= n; row++) {
            owner[0] = row;
            int column = 0;
            long[] best = new long[m + 1];
            Arrays.fill(best, INFINITY);
            boolean[] used = new boolean[m + 1];
            do {
                used[column] = true;
                int i = owner[column];
                long delta = INFINITY;
                int next = 0;
                for (int j = 1; j <= m; j++) {
                    if (used[j]) continue;
                    long reduced = cost[i - 1][j - 1] - u[i] - v[j];
                    if (reduced < best[j]) {
                        best[j] = reduced;
                        way[j] = column;
                    }
                    if (best[j] < delta) {
                        delta = best[j];
                        next = j;
                    }
                }
                for (int j = 0; j <= m; j++) {
                    if (used[j]) {
                        u[owner[j]] += delta;
                        v[j] -= delta;
                    } else {
                        best[j] -= delta;
                    }
                }
                column = next;
            } while (owner[column] != 0);
            do {
                int previous = way[column];
                owner[column] = owner[previous];
                column = previous;
            } while (column != 0);
        }
        int[] assignment = new int[n];
        for (int j = 1; j <= m; j++) {
            if (owner[j] != 0) assignment[owner[j] - 1] = j - 1;
        }
        long total = 0;
        for (int i = 0; i < n; i++) total += cost[i][assignment[i]];
        return new Result(total, assignment);
    }

    /** Maximum-weight assignment: the Hungarian algorithm on negated weights. */
    public static Result maxWeight(long[][] weight) {
        long[][] negated = new long[weight.length][];
        for (int i = 0; i < weight.length; i++) {
            negated[i] = new long[weight[i].length];
            for (int j = 0; j < weight[i].length; j++) negated[i][j] = -weight[i][j];
        }
        Result result = solve(negated);
        return new Result(-result.value(), result.assignment());
    }
}
