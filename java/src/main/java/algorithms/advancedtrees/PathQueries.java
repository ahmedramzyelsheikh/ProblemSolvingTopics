package algorithms.advancedtrees;

import java.util.Arrays;
import java.util.List;

public final class PathQueries {

    private final HeavyLight hld;
    private final int n;
    private final long[] sum;
    private final long[] max;

    public PathQueries(List<List<Integer>> adjacency, long[] values, int root) {
        if (values.length != adjacency.size()) throw new IllegalArgumentException("one value per vertex");
        hld = new HeavyLight(adjacency, root);
        n = adjacency.size();
        sum = new long[2 * n];
        max = new long[2 * n];
        Arrays.fill(max, Long.MIN_VALUE);
        for (int v = 0; v < n; v++) {
            sum[n + hld.position(v)] = values[v];
            max[n + hld.position(v)] = values[v];
        }
        for (int i = n - 1; i >= 1; i--) pull(i);
    }

    public HeavyLight decomposition() {
        return hld;
    }

    public void set(int v, long value) {
        int i = n + hld.position(v);
        sum[i] = value;
        max[i] = value;
        for (i /= 2; i >= 1; i /= 2) pull(i);
    }

    public long pathSum(int u, int v) {
        long total = 0;
        for (int[] s : hld.pathSegments(u, v)) total += range(s[0], s[1])[0];
        return total;
    }

    public long pathMax(int u, int v) {
        long best = Long.MIN_VALUE;
        for (int[] s : hld.pathSegments(u, v)) best = Math.max(best, range(s[0], s[1])[1]);
        return best;
    }

    public long subtreeSum(int v) {
        int[] r = hld.subtreeRange(v);
        return range(r[0], r[1])[0];
    }

    private void pull(int i) {
        sum[i] = sum[2 * i] + sum[2 * i + 1];
        max[i] = Math.max(max[2 * i], max[2 * i + 1]);
    }

    private long[] range(int l, int r) {
        long s = 0;
        long m = Long.MIN_VALUE;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if ((l & 1) == 1) {
                s += sum[l];
                m = Math.max(m, max[l++]);
            }
            if ((r & 1) == 1) {
                s += sum[--r];
                m = Math.max(m, max[r]);
            }
        }
        return new long[] {s, m};
    }
}
