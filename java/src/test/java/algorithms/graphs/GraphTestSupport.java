package algorithms.graphs;

import java.util.List;
import java.util.Random;

final class GraphTestSupport {

    private GraphTestSupport() {
    }

    static int[][] randomEdges(int n, int m, Random random) {
        int[][] edges = new int[m][];
        for (int i = 0; i < m; i++) edges[i] = new int[] {random.nextInt(n), random.nextInt(n)};
        return edges;
    }

    static int[][] floydWarshall(List<List<Integer>> graph) {
        int n = graph.size();
        int inf = 1 << 29;
        int[][] d = new int[n][n];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) d[i][j] = i == j ? 0 : inf;
        for (int v = 0; v < n; v++)
            for (int u : graph.get(v)) d[v][u] = Math.min(d[v][u], 1);
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) d[i][j] = Math.min(d[i][j], d[i][k] + d[k][j]);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) if (d[i][j] >= inf) d[i][j] = -1;
        return d;
    }

    static boolean hasEdge(List<List<Integer>> graph, int u, int v) {
        return graph.get(u).contains(v);
    }

    static boolean hasCycle(List<List<Integer>> graph) {
        int[][] d = floydWarshall(graph);
        for (int u = 0; u < graph.size(); u++)
            for (int v : graph.get(u)) if (d[v][u] != -1) return true;
        return false;
    }
}
