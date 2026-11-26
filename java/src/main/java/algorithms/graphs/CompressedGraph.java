package algorithms.graphs;

import java.util.Arrays;

public final class CompressedGraph {

    private final int[] start;
    private final int[] target;

    public CompressedGraph(int n, int[][] edges, boolean directed) {
        start = new int[n + 1];
        for (int[] e : edges) {
            GraphBuilder.checkVertex(n, e[0]);
            GraphBuilder.checkVertex(n, e[1]);
            start[e[0] + 1]++;
            if (!directed) start[e[1] + 1]++;
        }
        for (int i = 1; i <= n; i++) start[i] += start[i - 1];
        target = new int[start[n]];
        int[] fill = Arrays.copyOf(start, n);
        for (int[] e : edges) {
            target[fill[e[0]]++] = e[1];
            if (!directed) target[fill[e[1]]++] = e[0];
        }
    }

    public int vertexCount() {
        return start.length - 1;
    }

    public int[] neighbours(int v) {
        return Arrays.copyOfRange(target, start[v], start[v + 1]);
    }

    public int degree(int v) {
        return start[v + 1] - start[v];
    }

    public int neighbour(int v, int index) {
        return target[start[v] + index];
    }
}
