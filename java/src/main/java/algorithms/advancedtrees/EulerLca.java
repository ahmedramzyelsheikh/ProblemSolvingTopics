package algorithms.advancedtrees;

import algorithms.rangequeries.SparseTable;
import algorithms.trees.EulerTour;
import algorithms.trees.TreeTraversal;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class EulerLca {

    private final int[] first;
    private final SparseTable<long[]> table;

    public EulerLca(List<List<Integer>> adjacency, int root) {
        int[] depth = TreeTraversal.rootTree(adjacency, root).depth();
        List<Integer> walk = EulerTour.walk(adjacency, root);
        first = new int[adjacency.size()];
        Arrays.fill(first, -1);
        List<long[]> items = new ArrayList<>(walk.size());
        for (int i = 0; i < walk.size(); i++) {
            int v = walk.get(i);
            if (first[v] < 0) first[v] = i;
            items.add(new long[] {depth[v], v});
        }
        table = new SparseTable<>(items, (a, b) -> a[0] < b[0] || (a[0] == b[0] && a[1] <= b[1]) ? a : b);
    }

    public int lca(int u, int v) {
        int l = Math.min(first[u], first[v]);
        int r = Math.max(first[u], first[v]);
        return (int) table.query(l, r + 1)[1];
    }
}
