package algorithms.flows;

import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.List;

/** Edmonds' blossom algorithm: maximum matching in any graph, O(V³). */
public final class GeneralMatching {

    private final int n;
    private final List<List<Integer>> adjacency;
    private final int[] match;
    private final int[] parent;
    private final int[] base;
    private final boolean[] used;
    private final boolean[] inBlossom;

    private GeneralMatching(int n, List<List<Integer>> adjacency) {
        this.n = n;
        this.adjacency = adjacency;
        match = new int[n];
        parent = new int[n];
        base = new int[n];
        used = new boolean[n];
        inBlossom = new boolean[n];
        Arrays.fill(match, -1);
    }

    /** Returns match[v] = partner of v, or −1. */
    public static int[] solve(int n, List<List<Integer>> adjacency) {
        GeneralMatching m = new GeneralMatching(n, adjacency);
        for (int root = 0; root < n; root++) {
            if (m.match[root] >= 0) continue;
            int v = m.findPath(root);
            while (v >= 0) {
                int pv = m.parent[v];
                int next = m.match[pv];
                m.match[v] = pv;
                m.match[pv] = v;
                v = next;
            }
        }
        return m.match;
    }

    public static int size(int[] match) {
        int count = 0;
        for (int partner : match) {
            if (partner >= 0) count++;
        }
        return count / 2;
    }

    private int lca(int a, int b) {
        boolean[] seen = new boolean[n];
        while (true) {
            a = base[a];
            seen[a] = true;
            if (match[a] < 0) break;
            a = parent[match[a]];
        }
        while (true) {
            b = base[b];
            if (seen[b]) return b;
            b = parent[match[b]];
        }
    }

    private void markPath(int v, int b, int child) {
        while (base[v] != b) {
            inBlossom[base[v]] = true;
            inBlossom[base[match[v]]] = true;
            parent[v] = child;
            child = match[v];
            v = parent[match[v]];
        }
    }

    private int findPath(int root) {
        Arrays.fill(used, false);
        Arrays.fill(parent, -1);
        for (int i = 0; i < n; i++) base[i] = i;
        used[root] = true;
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        queue.add(root);
        while (!queue.isEmpty()) {
            int v = queue.poll();
            for (int to : adjacency.get(v)) {
                if (base[v] == base[to] || match[v] == to) continue;
                if (to == root || (match[to] >= 0 && parent[match[to]] >= 0)) {
                    int currentBase = lca(v, to);
                    Arrays.fill(inBlossom, false);
                    markPath(v, currentBase, to);
                    markPath(to, currentBase, v);
                    for (int i = 0; i < n; i++) {
                        if (!inBlossom[base[i]]) continue;
                        base[i] = currentBase;
                        if (used[i]) continue;
                        used[i] = true;
                        queue.add(i);
                    }
                } else if (parent[to] < 0) {
                    parent[to] = v;
                    if (match[to] < 0) return to;
                    used[match[to]] = true;
                    queue.add(match[to]);
                }
            }
        }
        return -1;
    }
}
