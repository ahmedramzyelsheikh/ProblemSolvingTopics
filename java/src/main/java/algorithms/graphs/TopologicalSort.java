package algorithms.graphs;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Optional;
import java.util.PriorityQueue;
import java.util.Queue;

public final class TopologicalSort {

    private TopologicalSort() {
    }

    public static Optional<List<Integer>> kahn(List<List<Integer>> dag) {
        return byIndegree(dag, new ArrayDeque<>());
    }

    public static Optional<List<Integer>> smallest(List<List<Integer>> dag) {
        return byIndegree(dag, new PriorityQueue<>());
    }

    public static Optional<List<Integer>> byDfs(List<List<Integer>> dag) {
        int n = dag.size();
        int[] state = new int[n];
        int[] next = new int[n];
        List<Integer> postorder = new ArrayList<>();
        int[] path = new int[n];
        for (int root = 0; root < n; root++) {
            if (state[root] != 0) continue;
            int top = 0;
            state[root] = 1;
            path[top++] = root;
            while (top > 0) {
                int u = path[top - 1];
                if (next[u] < dag.get(u).size()) {
                    int v = dag.get(u).get(next[u]++);
                    if (state[v] == 1) return Optional.empty();
                    if (state[v] == 0) {
                        state[v] = 1;
                        path[top++] = v;
                    }
                } else {
                    state[u] = 2;
                    postorder.add(u);
                    top--;
                }
            }
        }
        Collections.reverse(postorder);
        return Optional.of(postorder);
    }

    private static Optional<List<Integer>> byIndegree(List<List<Integer>> dag, Queue<Integer> ready) {
        int[] degree = GraphBuilder.inDegrees(dag);
        for (int v = 0; v < dag.size(); v++) if (degree[v] == 0) ready.add(v);
        List<Integer> order = new ArrayList<>();
        while (!ready.isEmpty()) {
            int u = ready.poll();
            order.add(u);
            for (int v : dag.get(u)) if (--degree[v] == 0) ready.add(v);
        }
        return order.size() == dag.size() ? Optional.of(order) : Optional.empty();
    }
}
