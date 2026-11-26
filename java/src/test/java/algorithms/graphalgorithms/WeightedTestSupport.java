package algorithms.graphalgorithms;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;

final class WeightedTestSupport {

    static final long INF = Weighted.UNREACHABLE;
    static final long MINUS_INF = Weighted.NEGATIVE_INFINITY;

    private WeightedTestSupport() {
    }

    static List<Edge> randomEdges(int n, int m, long low, long high, Random random) {
        List<Edge> edges = new ArrayList<>();
        for (int i = 0; i < m; i++) edges.add(new Edge(random.nextInt(n), random.nextInt(n), low + random.nextInt((int) (high - low + 1))));
        return edges;
    }

    static long[][] relaxAllPairs(int n, List<Edge> edges) {
        long[][] d = new long[n][n];
        for (int s = 0; s < n; s++) {
            Arrays.fill(d[s], INF);
            d[s][s] = 0;
            for (int round = 0; round < n; round++)
                for (Edge e : edges)
                    if (d[s][e.from()] != INF && d[s][e.from()] + e.weight() < d[s][e.to()]) d[s][e.to()] = d[s][e.from()] + e.weight();
        }
        return d;
    }

    static boolean[][] reachability(int n, List<Edge> edges) {
        boolean[][] r = new boolean[n][n];
        for (int v = 0; v < n; v++) r[v][v] = true;
        for (Edge e : edges) r[e.from()][e.to()] = true;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
        return r;
    }

    static boolean[] onNegativeCycle(int n, List<Edge> edges) {
        boolean[] result = new boolean[n];
        for (int s = 0; s < n; s++) {
            long[] walk = new long[n];
            Arrays.fill(walk, INF);
            walk[s] = 0;
            for (int step = 0; step < 2 * n + 2; step++) {
                long[] next = new long[n];
                Arrays.fill(next, INF);
                for (Edge e : edges) if (walk[e.from()] != INF) next[e.to()] = Math.min(next[e.to()], walk[e.from()] + e.weight());
                walk = next;
                if (walk[s] != INF && walk[s] < 0) result[s] = true;
            }
        }
        return result;
    }

    static long cheapest(List<Edge> edges, int from, int to) {
        long best = INF;
        for (Edge e : edges) if (e.from() == from && e.to() == to) best = Math.min(best, e.weight());
        return best;
    }
}
