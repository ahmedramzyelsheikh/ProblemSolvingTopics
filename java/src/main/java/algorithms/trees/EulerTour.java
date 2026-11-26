package algorithms.trees;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class EulerTour {

    private final int[] tin;
    private final int[] tout;
    private final int[] order;

    private EulerTour(int[] tin, int[] tout, int[] order) {
        this.tin = tin;
        this.tout = tout;
        this.order = order;
    }

    public static EulerTour build(List<List<Integer>> adjacency, int root) {
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
        int n = adjacency.size();
        int[] tin = new int[n];
        int[] tout = new int[n];
        for (int i = 0; i < n; i++) tin[tree.preorder()[i]] = i;
        for (int v = 0; v < n; v++) tout[v] = tin[v] + tree.subtreeSize()[v] - 1;
        return new EulerTour(tin, tout, tree.preorder());
    }

    public int[] tin() {
        return tin.clone();
    }

    public int[] tout() {
        return tout.clone();
    }

    public int[] order() {
        return order.clone();
    }

    public boolean isAncestor(int ancestor, int v) {
        return tin[ancestor] <= tin[v] && tout[v] <= tout[ancestor];
    }

    public long[] subtreeSums(long[] value) {
        int n = order.length;
        long[] prefix = new long[n + 1];
        for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + value[order[i]];
        long[] sums = new long[n];
        for (int v = 0; v < n; v++) sums[v] = prefix[tout[v] + 1] - prefix[tin[v]];
        return sums;
    }

    public static List<Integer> walk(List<List<Integer>> adjacency, int root) {
        int n = adjacency.size();
        List<Integer> walk = new ArrayList<>(2 * n - 1);
        walk.add(root);
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        int[] nextChild = new int[n];
        List<Integer> path = new ArrayList<>(List.of(root));
        while (!path.isEmpty()) {
            int u = path.get(path.size() - 1);
            List<Integer> neighbours = adjacency.get(u);
            while (nextChild[u] < neighbours.size() && neighbours.get(nextChild[u]) == parent[u]) nextChild[u]++;
            if (nextChild[u] == neighbours.size()) {
                path.remove(path.size() - 1);
                if (!path.isEmpty()) walk.add(path.get(path.size() - 1));
                continue;
            }
            int v = neighbours.get(nextChild[u]++);
            parent[v] = u;
            path.add(v);
            walk.add(v);
        }
        return walk;
    }
}
