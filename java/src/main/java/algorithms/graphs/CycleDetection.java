package algorithms.graphs;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Optional;

public final class CycleDetection {

    private CycleDetection() {
    }

    public static Optional<List<Integer>> findDirected(List<List<Integer>> graph) {
        int n = graph.size();
        int[] state = new int[n];
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        int[] next = new int[n];
        int[] path = new int[n];
        for (int root = 0; root < n; root++) {
            if (state[root] != 0) continue;
            int top = 0;
            state[root] = 1;
            path[top++] = root;
            while (top > 0) {
                int u = path[top - 1];
                if (next[u] < graph.get(u).size()) {
                    int v = graph.get(u).get(next[u]++);
                    if (state[v] == 1) {
                        List<Integer> cycle = new ArrayList<>();
                        for (int x = u; x != v; x = parent[x]) cycle.add(x);
                        cycle.add(v);
                        Collections.reverse(cycle);
                        return Optional.of(cycle);
                    }
                    if (state[v] == 0) {
                        state[v] = 1;
                        parent[v] = u;
                        path[top++] = v;
                    }
                } else {
                    state[u] = 2;
                    top--;
                }
            }
        }
        return Optional.empty();
    }

    public static Optional<List<Integer>> findUndirected(int n, int[][] edges) {
        List<List<int[]>> adjacency = new ArrayList<>();
        for (int i = 0; i < n; i++) adjacency.add(new ArrayList<>());
        for (int id = 0; id < edges.length; id++) {
            int u = edges[id][0];
            int v = edges[id][1];
            GraphBuilder.checkVertex(n, u);
            GraphBuilder.checkVertex(n, v);
            if (u == v) return Optional.of(List.of(u));
            adjacency.get(u).add(new int[] {v, id});
            adjacency.get(v).add(new int[] {u, id});
        }
        int[] parent = new int[n];
        int[] parentEdge = new int[n];
        int[] depth = new int[n];
        Arrays.fill(parent, -1);
        Arrays.fill(parentEdge, -1);
        Arrays.fill(depth, -1);
        int[] next = new int[n];
        int[] path = new int[n];
        for (int root = 0; root < n; root++) {
            if (depth[root] != -1) continue;
            int top = 0;
            depth[root] = 0;
            path[top++] = root;
            while (top > 0) {
                int u = path[top - 1];
                if (next[u] == adjacency.get(u).size()) {
                    top--;
                    continue;
                }
                int[] edge = adjacency.get(u).get(next[u]++);
                int v = edge[0];
                if (edge[1] == parentEdge[u]) continue;
                if (depth[v] == -1) {
                    depth[v] = depth[u] + 1;
                    parent[v] = u;
                    parentEdge[v] = edge[1];
                    path[top++] = v;
                    continue;
                }
                if (depth[v] > depth[u]) continue;
                List<Integer> cycle = new ArrayList<>();
                for (int x = u; x != v; x = parent[x]) cycle.add(x);
                cycle.add(v);
                Collections.reverse(cycle);
                return Optional.of(cycle);
            }
        }
        return Optional.empty();
    }
}
