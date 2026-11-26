package algorithms.graphalgorithms;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Optional;

public final class BellmanFord {

    public record Result(long[] distance, int[] parent, boolean negativeCycle) {
    }

    private BellmanFord() {
    }

    public static Result run(int n, List<Edge> edges, int source) {
        long[] distance = new long[n];
        int[] parent = new int[n];
        Arrays.fill(distance, Weighted.UNREACHABLE);
        Arrays.fill(parent, -1);
        distance[source] = 0;
        for (int round = 0; round + 1 < n; round++) {
            boolean changed = false;
            for (Edge e : edges) {
                if (distance[e.from()] == Weighted.UNREACHABLE) continue;
                if (distance[e.from()] + e.weight() >= distance[e.to()]) continue;
                distance[e.to()] = distance[e.from()] + e.weight();
                parent[e.to()] = e.from();
                changed = true;
            }
            if (!changed) break;
        }
        List<List<Integer>> outgoing = new ArrayList<>();
        for (int i = 0; i < n; i++) outgoing.add(new ArrayList<>());
        boolean[] marked = new boolean[n];
        ArrayDeque<Integer> spread = new ArrayDeque<>();
        for (Edge e : edges) {
            outgoing.get(e.from()).add(e.to());
            if (distance[e.from()] == Weighted.UNREACHABLE) continue;
            if (distance[e.from()] + e.weight() < distance[e.to()] && !marked[e.to()]) {
                marked[e.to()] = true;
                spread.add(e.to());
            }
        }
        boolean negativeCycle = !spread.isEmpty();
        while (!spread.isEmpty()) {
            int u = spread.poll();
            distance[u] = Weighted.NEGATIVE_INFINITY;
            for (int v : outgoing.get(u)) {
                if (marked[v]) continue;
                marked[v] = true;
                spread.add(v);
            }
        }
        return new Result(distance, parent, negativeCycle);
    }

    public static Optional<List<Integer>> findNegativeCycle(int n, List<Edge> edges) {
        long[] distance = new long[n];
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        int last = -1;
        for (int round = 0; round < n; round++) {
            last = -1;
            for (Edge e : edges) {
                if (distance[e.from()] + e.weight() >= distance[e.to()]) continue;
                distance[e.to()] = distance[e.from()] + e.weight();
                parent[e.to()] = e.from();
                last = e.to();
            }
            if (last == -1) return Optional.empty();
        }
        int v = last;
        for (int i = 0; i < n; i++) v = parent[v];
        List<Integer> cycle = new ArrayList<>(List.of(v));
        for (int u = parent[v]; u != v; u = parent[u]) cycle.add(u);
        Collections.reverse(cycle);
        return Optional.of(cycle);
    }
}
