package algorithms.graphs;

import java.util.ArrayList;
import java.util.List;

public final class GraphBuilder {

    private GraphBuilder() {
    }

    public static List<List<Integer>> fromEdges(int n, int[][] edges, boolean directed) {
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (int[] e : edges) {
            checkVertex(n, e[0]);
            checkVertex(n, e[1]);
            graph.get(e[0]).add(e[1]);
            if (!directed) graph.get(e[1]).add(e[0]);
        }
        return graph;
    }

    public static int[][] adjacencyMatrix(int n, int[][] edges, boolean directed) {
        int[][] matrix = new int[n][n];
        for (int[] e : edges) {
            checkVertex(n, e[0]);
            checkVertex(n, e[1]);
            matrix[e[0]][e[1]]++;
            if (!directed && e[0] != e[1]) matrix[e[1]][e[0]]++;
        }
        return matrix;
    }

    public static int[] inDegrees(List<List<Integer>> graph) {
        int[] degree = new int[graph.size()];
        for (List<Integer> neighbours : graph)
            for (int v : neighbours) degree[v]++;
        return degree;
    }

    static void checkVertex(int n, int v) {
        if (v < 0 || v >= n) throw new IndexOutOfBoundsException("vertex out of range");
    }
}
