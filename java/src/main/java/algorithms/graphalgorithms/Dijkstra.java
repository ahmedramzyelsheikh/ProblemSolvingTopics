package algorithms.graphalgorithms;

import algorithms.graphalgorithms.Weighted.Arc;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.PriorityQueue;

public final class Dijkstra {

    public record ShortestPaths(long[] distance, int[] parent) {
    }

    private Dijkstra() {
    }

    public static ShortestPaths run(List<List<Arc>> graph, int source) {
        int n = graph.size();
        long[] distance = new long[n];
        int[] parent = new int[n];
        Arrays.fill(distance, Weighted.UNREACHABLE);
        Arrays.fill(parent, -1);
        PriorityQueue<long[]> heap = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        distance[source] = 0;
        heap.add(new long[] {0, source});
        while (!heap.isEmpty()) {
            long[] top = heap.poll();
            int u = (int) top[1];
            if (top[0] != distance[u]) continue;
            for (Arc arc : graph.get(u)) {
                if (arc.weight() < 0) throw new IllegalArgumentException("Dijkstra needs non-negative weights");
                long candidate = top[0] + arc.weight();
                if (candidate >= distance[arc.to()]) continue;
                distance[arc.to()] = candidate;
                parent[arc.to()] = u;
                heap.add(new long[] {candidate, arc.to()});
            }
        }
        return new ShortestPaths(distance, parent);
    }

    public static long[] dense(long[][] weight, int source) {
        int n = weight.length;
        long[] distance = new long[n];
        Arrays.fill(distance, Weighted.UNREACHABLE);
        boolean[] done = new boolean[n];
        distance[source] = 0;
        for (int round = 0; round < n; round++) {
            int u = -1;
            for (int v = 0; v < n; v++)
                if (!done[v] && distance[v] != Weighted.UNREACHABLE && (u == -1 || distance[v] < distance[u])) u = v;
            if (u == -1) break;
            done[u] = true;
            for (int v = 0; v < n; v++) {
                if (weight[u][v] == Weighted.UNREACHABLE) continue;
                if (weight[u][v] < 0) throw new IllegalArgumentException("Dijkstra needs non-negative weights");
                distance[v] = Math.min(distance[v], distance[u] + weight[u][v]);
            }
        }
        return distance;
    }

    public static List<Integer> pathTo(ShortestPaths paths, int target) {
        List<Integer> path = new ArrayList<>();
        if (paths.distance()[target] == Weighted.UNREACHABLE) return path;
        for (int v = target; v != -1; v = paths.parent()[v]) path.add(v);
        Collections.reverse(path);
        return path;
    }
}
