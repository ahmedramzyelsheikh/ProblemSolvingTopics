package algorithms.advancedtrees;

import algorithms.trees.TreeTraversal;
import java.util.ArrayList;
import java.util.List;
import java.util.function.BiFunction;
import java.util.function.BinaryOperator;

public final class Rerooting {

    @FunctionalInterface
    public interface EdgeLift<T> {
        T apply(T childValue, int child, int parent);
    }

    private Rerooting() {
    }

    public static <T> List<T> reroot(List<List<Integer>> adjacency, T identity, BinaryOperator<T> merge, EdgeLift<T> addEdge,
            BiFunction<T, Integer, T> addVertex) {
        int n = adjacency.size();
        List<T> answer = new ArrayList<>(n);
        if (n == 0) return answer;
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
        int[] parent = tree.parent();
        List<T> down = new ArrayList<>(n);
        List<T> up = new ArrayList<>(n);
        for (int i = 0; i < n; i++) {
            down.add(identity);
            up.add(identity);
            answer.add(identity);
        }
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            T acc = identity;
            for (int c : adjacency.get(v)) {
                if (c != parent[v]) acc = merge.apply(acc, addEdge.apply(down.get(c), c, v));
            }
            down.set(v, addVertex.apply(acc, v));
        }
        for (int v : tree.preorder()) {
            List<Integer> neighbours = adjacency.get(v);
            int m = neighbours.size();
            List<T> parts = new ArrayList<>(m);
            for (int c : neighbours) parts.add(c == parent[v] ? up.get(v) : addEdge.apply(down.get(c), c, v));
            List<T> suffix = new ArrayList<>(m + 1);
            for (int i = 0; i <= m; i++) suffix.add(identity);
            for (int i = m - 1; i >= 0; i--) suffix.set(i, merge.apply(parts.get(i), suffix.get(i + 1)));
            answer.set(v, addVertex.apply(suffix.get(0), v));
            T prefix = identity;
            for (int i = 0; i < m; i++) {
                int c = neighbours.get(i);
                if (c != parent[v]) up.set(c, addEdge.apply(addVertex.apply(merge.apply(prefix, suffix.get(i + 1)), v), v, c));
                prefix = merge.apply(prefix, parts.get(i));
            }
        }
        return answer;
    }

    public static long[] sumOfDistances(List<List<Integer>> adjacency) {
        List<long[]> result = reroot(adjacency, new long[] {0, 0},
                (a, b) -> new long[] {a[0] + b[0], a[1] + b[1]},
                (child, c, p) -> new long[] {child[0], child[1] + child[0]},
                (acc, v) -> new long[] {acc[0] + 1, acc[1]});
        return result.stream().mapToLong(item -> item[1]).toArray();
    }

    public static int[] farthestDistances(List<List<Integer>> adjacency) {
        List<Integer> result = reroot(adjacency, 0, Math::max, (height, c, p) -> height + 1, (acc, v) -> acc);
        return result.stream().mapToInt(Integer::intValue).toArray();
    }
}
