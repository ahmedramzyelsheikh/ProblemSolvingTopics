package algorithms.graphs;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class DepthFirstSearch {

    public record Result(int[] parent, int[] tin, int[] tout, List<Integer> preorder, List<Integer> postorder) {
    }

    public record Components(int count, int[] id) {
    }

    private DepthFirstSearch() {
    }

    public static Result run(List<List<Integer>> graph) {
        int n = graph.size();
        int[] parent = new int[n];
        int[] tin = new int[n];
        int[] tout = new int[n];
        Arrays.fill(parent, -1);
        Arrays.fill(tin, -1);
        Arrays.fill(tout, -1);
        List<Integer> preorder = new ArrayList<>();
        List<Integer> postorder = new ArrayList<>();
        int[] next = new int[n];
        int timer = 0;
        int[] path = new int[n];
        for (int root = 0; root < n; root++) {
            if (tin[root] != -1) continue;
            int top = 0;
            tin[root] = timer++;
            preorder.add(root);
            path[top++] = root;
            while (top > 0) {
                int u = path[top - 1];
                if (next[u] < graph.get(u).size()) {
                    int v = graph.get(u).get(next[u]++);
                    if (tin[v] != -1) continue;
                    parent[v] = u;
                    tin[v] = timer++;
                    preorder.add(v);
                    path[top++] = v;
                } else {
                    tout[u] = timer++;
                    postorder.add(u);
                    top--;
                }
            }
        }
        return new Result(parent, tin, tout, preorder, postorder);
    }

    public static Components connectedComponents(List<List<Integer>> undirected) {
        int n = undirected.size();
        int[] id = new int[n];
        Arrays.fill(id, -1);
        int count = 0;
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        for (int s = 0; s < n; s++) {
            if (id[s] != -1) continue;
            id[s] = count;
            stack.push(s);
            while (!stack.isEmpty()) {
                int u = stack.pop();
                for (int v : undirected.get(u)) {
                    if (id[v] != -1) continue;
                    id[v] = count;
                    stack.push(v);
                }
            }
            count++;
        }
        return new Components(count, id);
    }
}
