package algorithms.graphalgorithms;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class BiconnectedComponents {

    public record VertexComponents(int count, int[] id) {
    }

    private BiconnectedComponents() {
    }

    public static VertexComponents twoEdgeConnected(int n, int[][] edges) {
        boolean[] isBridge = new boolean[edges.length];
        for (int id : Bridges.find(n, edges).bridges()) isBridge[id] = true;
        List<List<int[]>> graph = Bridges.incidence(n, edges);
        int[] componentId = new int[n];
        Arrays.fill(componentId, -1);
        int count = 0;
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        for (int s = 0; s < n; s++) {
            if (componentId[s] != -1) continue;
            componentId[s] = count;
            stack.push(s);
            while (!stack.isEmpty()) {
                int u = stack.pop();
                for (int[] arc : graph.get(u)) {
                    if (isBridge[arc[1]] || componentId[arc[0]] != -1) continue;
                    componentId[arc[0]] = count;
                    stack.push(arc[0]);
                }
            }
            count++;
        }
        return new VertexComponents(count, componentId);
    }

    public static List<List<Integer>> blocks(int n, int[][] edges) {
        List<List<int[]>> graph = Bridges.incidence(n, edges);
        int[] tin = new int[n];
        int[] low = new int[n];
        int[] parentEdge = new int[n];
        int[] next = new int[n];
        Arrays.fill(tin, -1);
        Arrays.fill(parentEdge, -1);
        boolean[] used = new boolean[edges.length];
        ArrayDeque<Integer> edgeStack = new ArrayDeque<>();
        List<List<Integer>> blocks = new ArrayList<>();
        for (int id = 0; id < edges.length; id++) {
            if (edges[id][0] != edges[id][1]) continue;
            blocks.add(new ArrayList<>(List.of(id)));
            used[id] = true;
        }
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
                    int id = arc[1];
                    if (id == parentEdge[u] || used[id]) continue;
                    used[id] = true;
                    edgeStack.push(id);
                    if (tin[v] != -1) {
                        low[u] = Math.min(low[u], tin[v]);
                        continue;
                    }
                    parentEdge[v] = id;
                    tin[v] = low[v] = timer++;
                    path[top++] = v;
                    continue;
                }
                top--;
                if (top == 0) continue;
                int p = path[top - 1];
                low[p] = Math.min(low[p], low[u]);
                if (low[u] < tin[p]) continue;
                List<Integer> block = new ArrayList<>();
                while (true) {
                    int id = edgeStack.pop();
                    block.add(id);
                    if (id == parentEdge[u]) break;
                }
                Collections.sort(block);
                blocks.add(block);
            }
        }
        return blocks;
    }
}
