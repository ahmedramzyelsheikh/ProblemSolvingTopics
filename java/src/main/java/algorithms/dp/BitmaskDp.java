package algorithms.dp;

import java.util.Arrays;
import java.util.List;

public final class BitmaskDp {

    private BitmaskDp() {
    }

    public static long tspMinCycle(long[][] dist) {
        int n = dist.length;
        if (n == 0) throw new IllegalArgumentException("no cities");
        if (n == 1) return 0;
        long none = Long.MAX_VALUE / 4;
        int full = 1 << n;
        long[][] best = new long[full][n];
        for (long[] row : best) Arrays.fill(row, none);
        best[1][0] = 0;
        for (int mask = 1; mask < full; mask += 2) {
            for (int v = 0; v < n; v++) {
                if (best[mask][v] == none) continue;
                for (int w = 0; w < n; w++) {
                    if ((mask >> w & 1) == 1 || dist[v][w] < 0) continue;
                    int next = mask | 1 << w;
                    best[next][w] = Math.min(best[next][w], best[mask][v] + dist[v][w]);
                }
            }
        }
        long answer = none;
        for (int v = 1; v < n; v++) {
            if (best[full - 1][v] != none && dist[v][0] >= 0) answer = Math.min(answer, best[full - 1][v] + dist[v][0]);
        }
        return answer == none ? -1 : answer;
    }

    public static long countHamiltonianPaths(List<List<Integer>> out, long mod) {
        int n = out.size();
        if (n == 0) return 0;
        int full = 1 << n;
        long[][] ways = new long[full][n];
        ways[1][0] = 1 % mod;
        for (int mask = 1; mask < full; mask += 2) {
            if ((mask >> (n - 1) & 1) == 1 && mask != full - 1) continue;
            for (int v = 0; v < n; v++) {
                if (ways[mask][v] == 0) continue;
                for (int w : out.get(v)) {
                    if ((mask >> w & 1) == 1) continue;
                    int next = mask | 1 << w;
                    ways[next][w] = (ways[next][w] + ways[mask][v]) % mod;
                }
            }
        }
        return ways[full - 1][n - 1];
    }

    public static int minRides(int[] weights, int capacity) {
        int n = weights.length;
        for (int w : weights) if (w > capacity) throw new IllegalArgumentException("a person is heavier than the capacity");
        if (n == 0) return 0;
        int full = 1 << n;
        int[] rides = new int[full];
        int[] load = new int[full];
        Arrays.fill(rides, n + 1);
        rides[0] = 1;
        for (int mask = 1; mask < full; mask++) {
            for (int p = 0; p < n; p++) {
                if ((mask >> p & 1) == 0) continue;
                int prev = mask ^ 1 << p;
                int r = rides[prev];
                int l = load[prev];
                if (l + weights[p] <= capacity) {
                    l += weights[p];
                } else {
                    r++;
                    l = weights[p];
                }
                if (r < rides[mask] || (r == rides[mask] && l < load[mask])) {
                    rides[mask] = r;
                    load[mask] = l;
                }
            }
        }
        return rides[full - 1];
    }

    public static long minAssignment(long[][] cost) {
        int n = cost.length;
        int full = 1 << n;
        long[] best = new long[full];
        Arrays.fill(best, Long.MAX_VALUE);
        best[0] = 0;
        for (int mask = 0; mask < full; mask++) {
            if (best[mask] == Long.MAX_VALUE) continue;
            int row = Integer.bitCount(mask);
            if (row == n) continue;
            for (int column = 0; column < n; column++) {
                if ((mask >> column & 1) == 1) continue;
                int next = mask | 1 << column;
                best[next] = Math.min(best[next], best[mask] + cost[row][column]);
            }
        }
        return best[full - 1];
    }
}
