package algorithms.advancedtrees;

import algorithms.trees.TreeTraversal;
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public final class SmallToLarge {

    private SmallToLarge() {
    }

    public static int[] subtreeDistinctCounts(List<List<Integer>> adjacency, int[] colours, int root) {
        int n = adjacency.size();
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
        List<Set<Integer>> sets = new java.util.ArrayList<>(n);
        for (int v = 0; v < n; v++) sets.add(new HashSet<>());
        int[] answer = new int[n];
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            sets.get(v).add(colours[v]);
            answer[v] = sets.get(v).size();
            int p = tree.parent()[v];
            if (p < 0) continue;
            if (sets.get(p).size() < sets.get(v).size()) {
                Set<Integer> t = sets.get(p);
                sets.set(p, sets.get(v));
                sets.set(v, t);
            }
            sets.get(p).addAll(sets.get(v));
            sets.set(v, new HashSet<>());
        }
        return answer;
    }

    public static long[] subtreeModeSums(List<List<Integer>> adjacency, int[] colours, int root) {
        int n = adjacency.size();
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
        int[] parent = tree.parent();
        int[] size = tree.subtreeSize();
        int[] preorder = tree.preorder();
        int[] sorted = Arrays.stream(colours).distinct().sorted().toArray();
        int[] ids = new int[n];
        for (int v = 0; v < n; v++) ids[v] = Arrays.binarySearch(sorted, colours[v]);
        int[] tin = new int[n];
        for (int i = 0; i < n; i++) tin[preorder[i]] = i;
        int[] heavy = new int[n];
        Arrays.fill(heavy, -1);
        for (int v = 0; v < n; v++) {
            for (int c : adjacency.get(v)) {
                if (c != parent[v] && (heavy[v] < 0 || size[c] > size[heavy[v]])) heavy[v] = c;
            }
        }
        int[] count = new int[sorted.length];
        long[] best = {0, 0};
        long[] answer = new long[n];
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {root, 1, 0});
        while (!stack.isEmpty()) {
            int[] frame = stack.pop();
            int v = frame[0];
            boolean keep = frame[1] == 1;
            if (frame[2] == 0) {
                stack.push(new int[] {v, frame[1], 1});
                for (int c : adjacency.get(v)) {
                    if (c != parent[v] && c != heavy[v]) stack.push(new int[] {c, 0, 0});
                }
            } else if (frame[2] == 1) {
                stack.push(new int[] {v, frame[1], 2});
                if (heavy[v] >= 0) stack.push(new int[] {heavy[v], 1, 0});
            } else {
                add(v, colours, ids, count, best);
                for (int c : adjacency.get(v)) {
                    if (c == parent[v] || c == heavy[v]) continue;
                    for (int i = tin[c]; i < tin[c] + size[c]; i++) add(preorder[i], colours, ids, count, best);
                }
                answer[v] = best[1];
                if (!keep) {
                    for (int i = tin[v]; i < tin[v] + size[v]; i++) count[ids[preorder[i]]]--;
                    best[0] = 0;
                    best[1] = 0;
                }
            }
        }
        return answer;
    }

    private static void add(int v, int[] colours, int[] ids, int[] count, long[] best) {
        long c = ++count[ids[v]];
        if (c > best[0]) {
            best[0] = c;
            best[1] = colours[v];
        } else if (c == best[0]) {
            best[1] += colours[v];
        }
    }
}
