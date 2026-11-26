package algorithms.graphalgorithms;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.TreeSet;

public final class StronglyConnectedComponents {

    public record Condensation(int count, int[] component, List<List<Integer>> dag) {
    }

    private StronglyConnectedComponents() {
    }

    public static Condensation tarjan(List<List<Integer>> graph) {
        int n = graph.size();
        int[] index = new int[n];
        int[] low = new int[n];
        boolean[] onStack = new boolean[n];
        int[] component = new int[n];
        Arrays.fill(index, -1);
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        int[] callVertex = new int[n];
        int[] callNext = new int[n];
        int timer = 0;
        int found = 0;
        for (int root = 0; root < n; root++) {
            if (index[root] != -1) continue;
            int top = 0;
            callVertex[top] = root;
            callNext[top++] = 0;
            while (top > 0) {
                int u = callVertex[top - 1];
                if (callNext[top - 1] == 0 && index[u] == -1) {
                    index[u] = low[u] = timer++;
                    stack.push(u);
                    onStack[u] = true;
                }
                if (callNext[top - 1] < graph.get(u).size()) {
                    int v = graph.get(u).get(callNext[top - 1]++);
                    if (index[v] == -1) {
                        callVertex[top] = v;
                        callNext[top++] = 0;
                    } else if (onStack[v]) {
                        low[u] = Math.min(low[u], index[v]);
                    }
                    continue;
                }
                if (low[u] == index[u]) {
                    while (true) {
                        int w = stack.pop();
                        onStack[w] = false;
                        component[w] = found;
                        if (w == u) break;
                    }
                    found++;
                }
                top--;
                if (top > 0) low[callVertex[top - 1]] = Math.min(low[callVertex[top - 1]], low[u]);
            }
        }
        for (int v = 0; v < n; v++) component[v] = found - 1 - component[v];
        return build(graph, component, found);
    }

    public static Condensation kosaraju(List<List<Integer>> graph) {
        int n = graph.size();
        List<List<Integer>> reverse = new ArrayList<>();
        for (int i = 0; i < n; i++) reverse.add(new ArrayList<>());
        for (int u = 0; u < n; u++) for (int v : graph.get(u)) reverse.get(v).add(u);
        boolean[] seen = new boolean[n];
        List<Integer> finish = new ArrayList<>();
        int[] pathVertex = new int[n];
        int[] pathNext = new int[n];
        for (int root = 0; root < n; root++) {
            if (seen[root]) continue;
            seen[root] = true;
            int top = 0;
            pathVertex[top] = root;
            pathNext[top++] = 0;
            while (top > 0) {
                int u = pathVertex[top - 1];
                if (pathNext[top - 1] < graph.get(u).size()) {
                    int v = graph.get(u).get(pathNext[top - 1]++);
                    if (seen[v]) continue;
                    seen[v] = true;
                    pathVertex[top] = v;
                    pathNext[top++] = 0;
                } else {
                    finish.add(u);
                    top--;
                }
            }
        }
        int[] component = new int[n];
        Arrays.fill(component, -1);
        int count = 0;
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        for (int i = finish.size() - 1; i >= 0; i--) {
            int s = finish.get(i);
            if (component[s] != -1) continue;
            component[s] = count;
            stack.push(s);
            while (!stack.isEmpty()) {
                int u = stack.pop();
                for (int v : reverse.get(u)) {
                    if (component[v] != -1) continue;
                    component[v] = count;
                    stack.push(v);
                }
            }
            count++;
        }
        return build(graph, component, count);
    }

    private static Condensation build(List<List<Integer>> graph, int[] component, int count) {
        List<TreeSet<Integer>> sets = new ArrayList<>();
        for (int c = 0; c < count; c++) sets.add(new TreeSet<>());
        for (int u = 0; u < graph.size(); u++)
            for (int v : graph.get(u)) if (component[u] != component[v]) sets.get(component[u]).add(component[v]);
        List<List<Integer>> dag = new ArrayList<>();
        for (TreeSet<Integer> s : sets) dag.add(new ArrayList<>(s));
        return new Condensation(count, component, dag);
    }
}
