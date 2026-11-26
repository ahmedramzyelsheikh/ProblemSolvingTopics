package algorithms.graphalgorithms;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.ArrayList;
import java.util.List;

public final class FloydWarshall {

    public record AllPairs(long[][] distance, int[][] next) {
    }

    private FloydWarshall() {
    }

    public static AllPairs run(int n, List<Edge> edges) {
        long[][] d = new long[n][n];
        int[][] next = new int[n][n];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                d[i][j] = i == j ? 0 : Weighted.UNREACHABLE;
                next[i][j] = i == j ? i : -1;
            }
        for (Edge e : edges) {
            if (e.weight() >= d[e.from()][e.to()]) continue;
            d[e.from()][e.to()] = e.weight();
            next[e.from()][e.to()] = e.to();
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (d[i][k] == Weighted.UNREACHABLE) continue;
                for (int j = 0; j < n; j++) {
                    if (d[k][j] == Weighted.UNREACHABLE || d[i][k] + d[k][j] >= d[i][j]) continue;
                    d[i][j] = d[i][k] + d[k][j];
                    next[i][j] = next[i][k];
                }
            }
        boolean[] negative = new boolean[n];
        for (int k = 0; k < n; k++) negative[k] = d[k][k] < 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int k = 0; k < n; k++) {
                    if (!negative[k] || d[i][k] == Weighted.UNREACHABLE || d[k][j] == Weighted.UNREACHABLE) continue;
                    d[i][j] = Weighted.NEGATIVE_INFINITY;
                    next[i][j] = -1;
                    break;
                }
        return new AllPairs(d, next);
    }

    public static List<Integer> path(AllPairs pairs, int from, int to) {
        long d = pairs.distance()[from][to];
        List<Integer> path = new ArrayList<>();
        if (d == Weighted.UNREACHABLE || d == Weighted.NEGATIVE_INFINITY) return path;
        path.add(from);
        for (int v = from; v != to;) {
            v = pairs.next()[v][to];
            path.add(v);
        }
        return path;
    }

    public static boolean[][] transitiveClosure(boolean[][] adjacency) {
        int n = adjacency.length;
        boolean[][] reach = new boolean[n][];
        for (int i = 0; i < n; i++) {
            reach[i] = adjacency[i].clone();
            reach[i][i] = true;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (!reach[i][k]) continue;
                for (int j = 0; j < n; j++) if (reach[k][j]) reach[i][j] = true;
            }
        return reach;
    }
}
