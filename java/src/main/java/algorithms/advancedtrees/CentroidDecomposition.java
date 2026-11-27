package algorithms.advancedtrees;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public final class CentroidDecomposition {

    public record Ancestor(int centroid, int distance) {
    }

    private final int[] parent;
    private final int[] level;
    private final List<List<Ancestor>> ancestors;
    private int root = -1;

    public CentroidDecomposition(List<List<Integer>> adjacency) {
        int n = adjacency.size();
        parent = new int[n];
        Arrays.fill(parent, -1);
        level = new int[n];
        ancestors = new ArrayList<>(n);
        for (int v = 0; v < n; v++) ancestors.add(new ArrayList<>());
        if (n == 0) return;
        boolean[] removed = new boolean[n];
        int[] localParent = new int[n];
        int[] size = new int[n];
        int[] dist = new int[n];
        Deque<int[]> pending = new ArrayDeque<>();
        pending.push(new int[] {0, -1, 0});
        List<Integer> component = new ArrayList<>();
        while (!pending.isEmpty()) {
            int[] item = pending.pop();
            int start = item[0];
            component.clear();
            component.add(start);
            localParent[start] = -1;
            for (int i = 0; i < component.size(); i++) {
                int v = component.get(i);
                size[v] = 1;
                for (int c : adjacency.get(v)) {
                    if (removed[c] || c == localParent[v]) continue;
                    localParent[c] = v;
                    component.add(c);
                }
            }
            for (int i = component.size() - 1; i > 0; i--) size[localParent[component.get(i)]] += size[component.get(i)];
            int total = component.size();
            int centroid = start;
            for (boolean moved = true; moved;) {
                moved = false;
                for (int c : adjacency.get(centroid)) {
                    if (!removed[c] && c != localParent[centroid] && size[c] * 2 > total) {
                        centroid = c;
                        moved = true;
                        break;
                    }
                }
            }
            parent[centroid] = item[1];
            level[centroid] = item[2];
            if (item[1] < 0) root = centroid;
            Deque<Integer> bfs = new ArrayDeque<>();
            bfs.add(centroid);
            dist[centroid] = 0;
            localParent[centroid] = -1;
            while (!bfs.isEmpty()) {
                int u = bfs.poll();
                ancestors.get(u).add(new Ancestor(centroid, dist[u]));
                for (int c : adjacency.get(u)) {
                    if (removed[c] || c == localParent[u]) continue;
                    localParent[c] = u;
                    dist[c] = dist[u] + 1;
                    bfs.add(c);
                }
            }
            removed[centroid] = true;
            for (int c : adjacency.get(centroid)) {
                if (!removed[c]) pending.push(new int[] {c, centroid, item[2] + 1});
            }
        }
    }

    public int root() {
        return root;
    }

    public int parent(int v) {
        return parent[v];
    }

    public int level(int v) {
        return level[v];
    }

    public List<Ancestor> ancestors(int v) {
        return ancestors.get(v);
    }

    public static long countPathsOfLength(List<List<Integer>> adjacency, int length) {
        if (length < 1) throw new IllegalArgumentException("length must be positive");
        int n = adjacency.size();
        CentroidDecomposition decomposition = new CentroidDecomposition(adjacency);
        List<List<Long>> whole = new ArrayList<>(n);
        List<List<Long>> inner = new ArrayList<>(n);
        for (int v = 0; v < n; v++) {
            whole.add(new ArrayList<>());
            inner.add(new ArrayList<>());
        }
        for (int u = 0; u < n; u++) {
            List<Ancestor> list = decomposition.ancestors(u);
            for (int i = 0; i < list.size(); i++) {
                bump(whole.get(list.get(i).centroid()), list.get(i).distance());
                if (i + 1 < list.size()) bump(inner.get(list.get(i + 1).centroid()), list.get(i).distance());
            }
        }
        long ordered = 0;
        for (int c = 0; c < n; c++) ordered += pairs(whole.get(c), length) - pairs(inner.get(c), length);
        return ordered / 2;
    }

    private static void bump(List<Long> counts, int d) {
        while (counts.size() <= d) counts.add(0L);
        counts.set(d, counts.get(d) + 1);
    }

    private static long pairs(List<Long> counts, int length) {
        long total = 0;
        for (int d = Math.max(0, length - counts.size() + 1); d < counts.size() && d <= length; d++) {
            total += counts.get(d) * counts.get(length - d);
        }
        return total;
    }
}
