package algorithms.trees;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class TreeDiameter {

    public record Edge(int to, long weight) {
    }

    public record Diameter(long length, List<Integer> path) {
    }

    private TreeDiameter() {
    }

    public static List<List<Edge>> unitWeights(List<List<Integer>> adjacency) {
        List<List<Edge>> weighted = new ArrayList<>();
        for (List<Integer> neighbours : adjacency) {
            List<Edge> edges = new ArrayList<>();
            for (int v : neighbours) edges.add(new Edge(v, 1));
            weighted.add(edges);
        }
        return weighted;
    }

    public static long[] distancesFrom(List<List<Edge>> adjacency, int source) {
        return distancesFrom(adjacency, source, new int[adjacency.size()]);
    }

    public static long[] distancesFrom(List<List<Edge>> adjacency, int source, int[] parent) {
        int n = adjacency.size();
        long[] distance = new long[n];
        Arrays.fill(distance, -1);
        Arrays.fill(parent, -1);
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        distance[source] = 0;
        pending.push(source);
        while (!pending.isEmpty()) {
            int u = pending.pop();
            for (Edge e : adjacency.get(u)) {
                if (e.to() == parent[u]) continue;
                if (e.weight() < 0) throw new IllegalArgumentException("edge weights must be non-negative");
                parent[e.to()] = u;
                distance[e.to()] = distance[u] + e.weight();
                pending.push(e.to());
            }
        }
        return distance;
    }

    public static Diameter find(List<List<Edge>> adjacency) {
        if (adjacency.isEmpty()) throw new IllegalArgumentException("empty tree");
        int a = argMax(distancesFrom(adjacency, 0));
        int[] parent = new int[adjacency.size()];
        long[] fromA = distancesFrom(adjacency, a, parent);
        int b = argMax(fromA);
        List<Integer> path = new ArrayList<>();
        for (int v = b; v != -1; v = parent[v]) path.add(v);
        return new Diameter(fromA[b], path);
    }

    public static long[] eccentricities(List<List<Edge>> adjacency) {
        Diameter diameter = find(adjacency);
        long[] fromA = distancesFrom(adjacency, diameter.path().get(diameter.path().size() - 1));
        long[] fromB = distancesFrom(adjacency, diameter.path().get(0));
        long[] result = new long[adjacency.size()];
        for (int v = 0; v < result.length; v++) result[v] = Math.max(fromA[v], fromB[v]);
        return result;
    }

    public static List<Integer> centers(List<List<Integer>> adjacency) {
        int n = adjacency.size();
        if (n == 0) throw new IllegalArgumentException("empty tree");
        if (n == 1) return List.of(0);
        int[] degree = new int[n];
        List<Integer> layer = new ArrayList<>();
        for (int v = 0; v < n; v++) {
            degree[v] = adjacency.get(v).size();
            if (degree[v] == 1) layer.add(v);
        }
        int remaining = n;
        while (remaining > 2) {
            remaining -= layer.size();
            List<Integer> next = new ArrayList<>();
            for (int leaf : layer) {
                for (int v : adjacency.get(leaf)) {
                    if (--degree[v] == 1) next.add(v);
                }
            }
            layer = next;
        }
        layer.sort(null);
        return layer;
    }

    private static int argMax(long[] values) {
        int best = 0;
        for (int i = 1; i < values.length; i++) if (values[i] > values[best]) best = i;
        return best;
    }
}
