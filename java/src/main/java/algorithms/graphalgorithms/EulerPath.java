package algorithms.graphalgorithms;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Optional;

public final class EulerPath {

    private EulerPath() {
    }

    public static Optional<List<Integer>> find(int n, int[][] edges, boolean directed) {
        return find(n, edges, directed, -1);
    }

    public static Optional<List<Integer>> find(int n, int[][] edges, boolean directed, int start) {
        List<List<int[]>> incident = new ArrayList<>();
        for (int i = 0; i < n; i++) incident.add(new ArrayList<>());
        int[] outDegree = new int[n];
        int[] inDegree = new int[n];
        for (int id = 0; id < edges.length; id++) {
            int u = edges[id][0];
            int v = edges[id][1];
            if (u < 0 || u >= n || v < 0 || v >= n) throw new IndexOutOfBoundsException("vertex out of range");
            incident.get(u).add(new int[] {v, id});
            outDegree[u]++;
            inDegree[v]++;
            if (!directed) incident.get(v).add(new int[] {u, id});
        }
        int first = -1;
        int odd = 0;
        int plus = 0;
        int minus = 0;
        for (int v = 0; v < n; v++) {
            if (directed) {
                int balance = outDegree[v] - inDegree[v];
                if (balance == 1) {
                    plus++;
                    first = v;
                } else if (balance == -1) {
                    minus++;
                } else if (balance != 0) {
                    return Optional.empty();
                }
            } else if ((outDegree[v] + inDegree[v]) % 2 == 1) {
                odd++;
                if (first == -1) first = v;
            }
        }
        boolean valid = directed ? (plus == 0 && minus == 0) || (plus == 1 && minus == 1) : odd == 0 || odd == 2;
        if (!valid) return Optional.empty();
        for (int v = 0; v < n && first == -1; v++) if (!incident.get(v).isEmpty()) first = v;
        if (start != -1) {
            if (start < 0 || start >= n) throw new IndexOutOfBoundsException("vertex out of range");
            boolean balanced = directed ? plus == 0 : odd == 0;
            boolean oddStart = (outDegree[start] + inDegree[start]) % 2 == 1;
            boolean allowed = balanced ? edges.length == 0 || !incident.get(start).isEmpty() : directed ? start == first : oddStart;
            if (!allowed) return Optional.empty();
            first = start;
        }
        if (edges.length == 0) return Optional.of(n == 0 ? List.of() : List.of(first == -1 ? 0 : first));
        boolean[] used = new boolean[edges.length];
        int[] next = new int[n];
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        stack.push(first);
        List<Integer> path = new ArrayList<>();
        while (!stack.isEmpty()) {
            int u = stack.peek();
            List<int[]> list = incident.get(u);
            while (next[u] < list.size() && used[list.get(next[u])[1]]) next[u]++;
            if (next[u] == list.size()) {
                path.add(stack.pop());
                continue;
            }
            int[] arc = list.get(next[u]++);
            used[arc[1]] = true;
            stack.push(arc[0]);
        }
        if (path.size() != edges.length + 1) return Optional.empty();
        Collections.reverse(path);
        return Optional.of(path);
    }
}
