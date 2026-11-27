package algorithms.dp;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class DagDp {

    public record WeightedArc(int from, int to, long weight) {
    }

    public record DagPaths(long[] distance, int[] parent) {
    }

    private DagDp() {
    }

    public static List<Integer> order(int n, List<WeightedArc> arcs) {
        int[] indegree = new int[n];
        List<List<Integer>> out = new ArrayList<>();
        for (int v = 0; v < n; v++) out.add(new ArrayList<>());
        for (WeightedArc arc : arcs) {
            if (arc.from() < 0 || arc.from() >= n || arc.to() < 0 || arc.to() >= n) throw new IndexOutOfBoundsException("vertex out of range");
            out.get(arc.from()).add(arc.to());
            indegree[arc.to()]++;
        }
        List<Integer> order = new ArrayList<>();
        for (int v = 0; v < n; v++) if (indegree[v] == 0) order.add(v);
        for (int i = 0; i < order.size(); i++) {
            for (int w : out.get(order.get(i))) {
                if (--indegree[w] == 0) order.add(w);
            }
        }
        if (order.size() != n) throw new IllegalArgumentException("the graph has a cycle");
        return order;
    }

    public static DagPaths longestPaths(int n, List<WeightedArc> arcs, int source) {
        return bestPaths(n, arcs, source, true);
    }

    public static DagPaths shortestPaths(int n, List<WeightedArc> arcs, int source) {
        return bestPaths(n, arcs, source, false);
    }

    public static List<Integer> pathTo(DagPaths paths, int source, int target) {
        long d = paths.distance()[target];
        if (d == Long.MIN_VALUE || d == Long.MAX_VALUE) return List.of();
        List<Integer> path = new ArrayList<>();
        for (int v = target; v != -1; v = v == source ? -1 : paths.parent()[v]) path.add(v);
        Collections.reverse(path);
        return path;
    }

    public static long[] countPaths(int n, List<WeightedArc> arcs, int source, long mod) {
        checkSource(n, source);
        List<Integer> order = order(n, arcs);
        List<List<WeightedArc>> out = outgoing(n, arcs);
        long[] ways = new long[n];
        ways[source] = 1 % mod;
        for (int v : order) {
            for (WeightedArc arc : out.get(v)) ways[arc.to()] = (ways[arc.to()] + ways[v]) % mod;
        }
        return ways;
    }

    private static void checkSource(int n, int source) {
        if (source < 0 || source >= n) throw new IndexOutOfBoundsException("source out of range");
    }

    private static List<List<WeightedArc>> outgoing(int n, List<WeightedArc> arcs) {
        List<List<WeightedArc>> out = new ArrayList<>();
        for (int v = 0; v < n; v++) out.add(new ArrayList<>());
        for (WeightedArc arc : arcs) out.get(arc.from()).add(arc);
        return out;
    }

    private static DagPaths bestPaths(int n, List<WeightedArc> arcs, int source, boolean longest) {
        checkSource(n, source);
        List<Integer> order = order(n, arcs);
        List<List<WeightedArc>> out = outgoing(n, arcs);
        long none = longest ? Long.MIN_VALUE : Long.MAX_VALUE;
        long[] distance = new long[n];
        Arrays.fill(distance, none);
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        distance[source] = 0;
        for (int v : order) {
            if (distance[v] == none) continue;
            for (WeightedArc arc : out.get(v)) {
                long candidate = distance[v] + arc.weight();
                if (distance[arc.to()] == none || (longest ? candidate > distance[arc.to()] : candidate < distance[arc.to()])) {
                    distance[arc.to()] = candidate;
                    parent[arc.to()] = v;
                }
            }
        }
        return new DagPaths(distance, parent);
    }
}
