package algorithms.graphs;

import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.List;

public final class ZeroOneBfs {

    public record Edge(int to, int weight) {
    }

    private ZeroOneBfs() {
    }

    public static int[] run(List<List<Edge>> graph, int source) {
        int n = graph.size();
        GraphBuilder.checkVertex(n, source);
        int[] distance = new int[n];
        Arrays.fill(distance, -1);
        boolean[] done = new boolean[n];
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        distance[source] = 0;
        pending.add(source);
        while (!pending.isEmpty()) {
            int u = pending.pollFirst();
            if (done[u]) continue;
            done[u] = true;
            for (Edge e : graph.get(u)) {
                if (e.weight() != 0 && e.weight() != 1) throw new IllegalArgumentException("weights must be 0 or 1");
                int candidate = distance[u] + e.weight();
                if (distance[e.to()] != -1 && distance[e.to()] <= candidate) continue;
                distance[e.to()] = candidate;
                if (e.weight() == 0) pending.addFirst(e.to());
                else pending.addLast(e.to());
            }
        }
        return distance;
    }
}
