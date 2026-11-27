package algorithms.advancedtrees;

import algorithms.rangequeries.MoAlgorithm;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class MoOnTrees {

    public record EntryExitOrder(int[] flat, int[] in, int[] out) {
    }

    private MoOnTrees() {
    }

    public static EntryExitOrder entryExit(List<List<Integer>> adjacency, int root) {
        int n = adjacency.size();
        int[] flat = new int[2 * n];
        int[] in = new int[n];
        int[] out = new int[n];
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        int[] nextChild = new int[n];
        List<Integer> path = new ArrayList<>(List.of(root));
        int size = 0;
        flat[size++] = root;
        while (!path.isEmpty()) {
            int u = path.get(path.size() - 1);
            List<Integer> neighbours = adjacency.get(u);
            while (nextChild[u] < neighbours.size() && neighbours.get(nextChild[u]) == parent[u]) nextChild[u]++;
            if (nextChild[u] == neighbours.size()) {
                out[u] = size;
                flat[size++] = u;
                path.remove(path.size() - 1);
                continue;
            }
            int v = neighbours.get(nextChild[u]++);
            parent[v] = u;
            in[v] = size;
            flat[size++] = v;
            path.add(v);
        }
        return new EntryExitOrder(flat, in, out);
    }

    public static int[] pathDistinct(List<List<Integer>> adjacency, int[] colours, int[][] queries) {
        int n = adjacency.size();
        int[] sorted = Arrays.stream(colours).distinct().sorted().toArray();
        int[] ids = new int[n];
        for (int v = 0; v < n; v++) ids[v] = Arrays.binarySearch(sorted, colours[v]);
        EntryExitOrder order = entryExit(adjacency, 0);
        BinaryLifting lifting = new BinaryLifting(adjacency, 0);
        int[][] ranges = new int[queries.length][];
        int[] extra = new int[queries.length];
        for (int q = 0; q < queries.length; q++) {
            int u = queries[q][0];
            int v = queries[q][1];
            if (u < 0 || u >= n || v < 0 || v >= n) throw new IndexOutOfBoundsException("vertex out of range");
            if (order.in()[u] > order.in()[v]) {
                int t = u;
                u = v;
                v = t;
            }
            int w = lifting.lca(u, v);
            if (w == u) {
                ranges[q] = new int[] {order.in()[u], order.in()[v] + 1};
                extra[q] = -1;
            } else {
                ranges[q] = new int[] {order.out()[u], order.in()[v] + 1};
                extra[q] = w;
            }
        }
        int block = Math.max(1, (int) (2 * n / Math.max(1.0, Math.sqrt(queries.length))));
        int[] count = new int[sorted.length];
        boolean[] inside = new boolean[n];
        int distinct = 0;
        int[] answer = new int[queries.length];
        int curL = 0;
        int curR = 0;
        for (int q : MoAlgorithm.order(ranges, block)) {
            int l = ranges[q][0];
            int r = ranges[q][1];
            while (curR < r) distinct += toggle(order.flat()[curR++], ids, count, inside);
            while (curL > l) distinct += toggle(order.flat()[--curL], ids, count, inside);
            while (curR > r) distinct += toggle(order.flat()[--curR], ids, count, inside);
            while (curL < l) distinct += toggle(order.flat()[curL++], ids, count, inside);
            int w = extra[q];
            answer[q] = distinct + (w >= 0 && count[ids[w]] == 0 ? 1 : 0);
        }
        return answer;
    }

    private static int toggle(int v, int[] ids, int[] count, boolean[] inside) {
        int c = ids[v];
        inside[v] = !inside[v];
        if (inside[v]) return count[c]++ == 0 ? 1 : 0;
        return --count[c] == 0 ? -1 : 0;
    }
}
