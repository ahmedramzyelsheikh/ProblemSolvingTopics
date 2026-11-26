package algorithms.graphalgorithms;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class Bridges {

    public record Result(List<Integer> bridges, List<Integer> articulationPoints) {
    }

    private Bridges() {
    }

    static List<List<int[]>> incidence(int n, int[][] edges) {
        List<List<int[]>> incident = new ArrayList<>();
        for (int i = 0; i < n; i++) incident.add(new ArrayList<>());
        for (int id = 0; id < edges.length; id++) {
            int u = edges[id][0];
            int v = edges[id][1];
            if (u < 0 || u >= n || v < 0 || v >= n) throw new IndexOutOfBoundsException("vertex out of range");
            incident.get(u).add(new int[] {v, id});
            if (u != v) incident.get(v).add(new int[] {u, id});
        }
        return incident;
    }

    public static Result find(int n, int[][] edges) {
        List<List<int[]>> graph = incidence(n, edges);
        int[] tin = new int[n];
        int[] low = new int[n];
        int[] parentEdge = new int[n];
        int[] next = new int[n];
        int[] children = new int[n];
        boolean[] cut = new boolean[n];
        Arrays.fill(tin, -1);
        Arrays.fill(parentEdge, -1);
        List<Integer> bridges = new ArrayList<>();
        int timer = 0;
        int[] path = new int[n];
        for (int root = 0; root < n; root++) {
            if (tin[root] != -1) continue;
            int top = 0;
            tin[root] = low[root] = timer++;
            path[top++] = root;
            while (top > 0) {
                int u = path[top - 1];
                if (next[u] < graph.get(u).size()) {
                    int[] arc = graph.get(u).get(next[u]++);
                    int v = arc[0];
                    if (arc[1] == parentEdge[u]) continue;
                    if (tin[v] != -1) {
                        low[u] = Math.min(low[u], tin[v]);
                        continue;
                    }
                    parentEdge[v] = arc[1];
                    tin[v] = low[v] = timer++;
                    children[u]++;
                    path[top++] = v;
                    continue;
                }
                top--;
                if (top == 0) {
                    if (children[u] >= 2) cut[u] = true;
                    continue;
                }
                int p = path[top - 1];
                low[p] = Math.min(low[p], low[u]);
                if (low[u] > tin[p]) bridges.add(parentEdge[u]);
                if (low[u] >= tin[p] && p != root) cut[p] = true;
            }
        }
        Collections.sort(bridges);
        List<Integer> points = new ArrayList<>();
        for (int v = 0; v < n; v++) if (cut[v]) points.add(v);
        return new Result(bridges, points);
    }
}
