package algorithms.advancedtrees;

import algorithms.trees.TreeTraversal;
import java.util.List;

public final class BinaryLifting {

    private final int[] depth;
    private final int[][] up;

    public BinaryLifting(List<List<Integer>> adjacency, int root) {
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
        int n = adjacency.size();
        depth = tree.depth();
        int levels = 1;
        while ((1 << levels) < n) levels++;
        up = new int[levels][n];
        for (int v = 0; v < n; v++) up[0][v] = tree.parent()[v] < 0 ? v : tree.parent()[v];
        for (int k = 1; k < levels; k++) {
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }

    public int depth(int v) {
        return depth[v];
    }

    public int kthAncestor(int v, int k) {
        if (k < 0 || k > depth[v]) return -1;
        for (int j = 0; k > 0; j++, k >>= 1) {
            if ((k & 1) == 1) v = up[j][v];
        }
        return v;
    }

    public int lca(int u, int v) {
        if (depth[u] < depth[v]) {
            int t = u;
            u = v;
            v = t;
        }
        u = kthAncestor(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int j = up.length - 1; j >= 0; j--) {
            if (up[j][u] != up[j][v]) {
                u = up[j][u];
                v = up[j][v];
            }
        }
        return up[0][u];
    }

    public int distance(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }

    public int kthOnPath(int u, int v, int k) {
        int w = lca(u, v);
        int upPart = depth[u] - depth[w];
        int total = upPart + depth[v] - depth[w];
        if (k < 0 || k > total) return -1;
        return k <= upPart ? kthAncestor(u, k) : kthAncestor(v, total - k);
    }
}
