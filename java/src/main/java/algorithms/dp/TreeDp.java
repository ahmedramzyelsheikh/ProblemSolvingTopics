package algorithms.dp;

import algorithms.trees.TreeTraversal;
import java.util.Arrays;
import java.util.List;

public final class TreeDp {

    private TreeDp() {
    }

    public static long maxWeightIndependentSet(List<List<Integer>> adjacency, long[] weight) {
        int n = adjacency.size();
        if (n == 0) return 0;
        if (weight.length != n) throw new IllegalArgumentException("one weight per vertex");
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
        long[] take = new long[n];
        long[] skip = new long[n];
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            take[v] = weight[v];
            for (int c : adjacency.get(v)) {
                if (c == tree.parent()[v]) continue;
                take[v] += skip[c];
                skip[v] += Math.max(take[c], skip[c]);
            }
        }
        return Math.max(take[0], skip[0]);
    }

    public static int maxMatching(List<List<Integer>> adjacency) {
        int n = adjacency.size();
        if (n == 0) return 0;
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
        int[] free = new int[n];
        int[] matched = new int[n];
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            int bestGain = -1;
            for (int c : adjacency.get(v)) {
                if (c == tree.parent()[v]) continue;
                int childBest = Math.max(free[c], matched[c]);
                free[v] += childBest;
                bestGain = Math.max(bestGain, free[c] + 1 - childBest);
            }
            matched[v] = bestGain < 0 ? 0 : free[v] + bestGain;
        }
        return Math.max(free[0], matched[0]);
    }

    public static int minVertexCover(List<List<Integer>> adjacency) {
        int n = adjacency.size();
        if (n == 0) return 0;
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
        int[] inside = new int[n];
        int[] outside = new int[n];
        Arrays.fill(inside, 1);
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            for (int c : adjacency.get(v)) {
                if (c == tree.parent()[v]) continue;
                inside[v] += Math.min(inside[c], outside[c]);
                outside[v] += inside[c];
            }
        }
        return Math.min(inside[0], outside[0]);
    }

    public static long countIndependentSets(List<List<Integer>> adjacency, long mod) {
        int n = adjacency.size();
        if (n == 0) return 1 % mod;
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
        long[] take = new long[n];
        long[] skip = new long[n];
        Arrays.fill(take, 1 % mod);
        Arrays.fill(skip, 1 % mod);
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            for (int c : adjacency.get(v)) {
                if (c == tree.parent()[v]) continue;
                take[v] = take[v] * skip[c] % mod;
                skip[v] = skip[v] * ((take[c] + skip[c]) % mod) % mod;
            }
        }
        return (take[0] + skip[0]) % mod;
    }
}
