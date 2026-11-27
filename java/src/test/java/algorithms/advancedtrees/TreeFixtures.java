package algorithms.advancedtrees;

import algorithms.trees.TreeTraversal;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;

final class TreeFixtures {

    private TreeFixtures() {
    }

    static List<List<Integer>> randomTree(int n, Random random, boolean pathLike) {
        List<Integer> label = new ArrayList<>();
        for (int i = 0; i < n; i++) label.add(i);
        Collections.shuffle(label, random);
        List<List<Integer>> adjacency = new ArrayList<>();
        for (int i = 0; i < n; i++) adjacency.add(new ArrayList<>());
        for (int v = 1; v < n; v++) {
            int p = pathLike ? v - 1 - random.nextInt(Math.min(v, 2)) : random.nextInt(v);
            adjacency.get(label.get(v)).add(label.get(p));
            adjacency.get(label.get(p)).add(label.get(v));
        }
        for (List<Integer> list : adjacency) Collections.shuffle(list, random);
        return adjacency;
    }

    static List<List<Integer>> randomTree(int n, Random random) {
        return randomTree(n, random, false);
    }

    static List<Integer> path(TreeTraversal.RootedTree tree, int u, int v) {
        List<Integer> left = new ArrayList<>();
        List<Integer> right = new ArrayList<>();
        while (u != v) {
            if (tree.depth()[u] >= tree.depth()[v]) {
                left.add(u);
                u = tree.parent()[u];
            } else {
                right.add(v);
                v = tree.parent()[v];
            }
        }
        left.add(u);
        Collections.reverse(right);
        left.addAll(right);
        return left;
    }

    static int highest(TreeTraversal.RootedTree tree, List<Integer> path) {
        int best = path.get(0);
        for (int x : path) if (tree.depth()[x] < tree.depth()[best]) best = x;
        return best;
    }

    static boolean inSubtree(TreeTraversal.RootedTree tree, int v, int x) {
        while (x != -1 && x != v) x = tree.parent()[x];
        return x == v;
    }
}
