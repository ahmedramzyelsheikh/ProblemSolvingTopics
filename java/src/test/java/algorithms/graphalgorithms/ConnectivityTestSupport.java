package algorithms.graphalgorithms;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

final class ConnectivityTestSupport {

    private ConnectivityTestSupport() {
    }

    static int[][] randomEdges(int n, int m, Random random) {
        int[][] edges = new int[m][];
        for (int i = 0; i < m; i++) edges[i] = new int[] {random.nextInt(n), random.nextInt(n)};
        return edges;
    }

    static List<List<Integer>> directed(int n, int[][] edges) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (int[] e : edges) graph.get(e[0]).add(e[1]);
        return graph;
    }

    static boolean[][] reach(int n, int[][] edges, boolean directed, int skipEdge, int skipVertex) {
        boolean[][] r = new boolean[n][n];
        for (int v = 0; v < n; v++) r[v][v] = v != skipVertex;
        for (int id = 0; id < edges.length; id++) {
            if (id == skipEdge) continue;
            int u = edges[id][0];
            int v = edges[id][1];
            if (u == skipVertex || v == skipVertex) continue;
            r[u][v] = true;
            if (!directed) r[v][u] = true;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
        return r;
    }

    static int countComponents(int n, boolean[][] r, int skipVertex) {
        boolean[] seen = new boolean[n];
        int count = 0;
        for (int v = 0; v < n; v++) {
            if (v == skipVertex || seen[v]) continue;
            count++;
            for (int u = 0; u < n; u++) if (r[v][u]) seen[u] = true;
        }
        return count;
    }
}
