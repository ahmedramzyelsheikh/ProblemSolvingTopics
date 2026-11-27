package algorithms.advancedtrees;

import algorithms.trees.TreeTraversal;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public final class HeavyLight {

    private final int[] parent;
    private final int[] depth;
    private final int[] size;
    private final int[] head;
    private final int[] position;
    private final int[] order;

    public HeavyLight(List<List<Integer>> adjacency, int root) {
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
        int n = adjacency.size();
        parent = tree.parent();
        depth = tree.depth();
        size = tree.subtreeSize();
        int[] heavy = new int[n];
        Arrays.fill(heavy, -1);
        for (int v = 0; v < n; v++) {
            for (int c : adjacency.get(v)) {
                if (c != parent[v] && (heavy[v] < 0 || size[c] > size[heavy[v]])) heavy[v] = c;
            }
        }
        head = new int[n];
        position = new int[n];
        order = new int[n];
        int next = 0;
        Deque<Integer> heads = new ArrayDeque<>();
        heads.push(root);
        while (!heads.isEmpty()) {
            int h = heads.pop();
            for (int v = h; v >= 0; v = heavy[v]) {
                head[v] = h;
                position[v] = next;
                order[next++] = v;
                for (int c : adjacency.get(v)) {
                    if (c != parent[v] && c != heavy[v]) heads.push(c);
                }
            }
        }
    }

    public int position(int v) {
        return position[v];
    }

    public int vertexAt(int index) {
        return order[index];
    }

    public int head(int v) {
        return head[v];
    }

    public int[] subtreeRange(int v) {
        return new int[] {position[v], position[v] + size[v]};
    }

    public int lca(int u, int v) {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) {
                int t = u;
                u = v;
                v = t;
            }
            u = parent[head[u]];
        }
        return depth[u] < depth[v] ? u : v;
    }

    public List<int[]> pathSegments(int u, int v) {
        return pathSegments(u, v, false);
    }

    public List<int[]> pathSegments(int u, int v, boolean edgesOnly) {
        List<int[]> segments = new ArrayList<>();
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) {
                int t = u;
                u = v;
                v = t;
            }
            segments.add(new int[] {position[head[u]], position[u] + 1});
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) {
            int t = u;
            u = v;
            v = t;
        }
        int from = position[u] + (edgesOnly ? 1 : 0);
        if (from <= position[v]) segments.add(new int[] {from, position[v] + 1});
        return segments;
    }
}
