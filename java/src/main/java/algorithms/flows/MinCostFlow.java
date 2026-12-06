package algorithms.flows;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.PriorityQueue;

/**
 * Minimum-cost flow by successive shortest paths. Bellman–Ford sets the first potentials (negative edge costs are
 * allowed, negative cycles are not); every later shortest path uses Dijkstra on reduced costs.
 */
public final class MinCostFlow {

    private static final long INFINITY = Long.MAX_VALUE / 4;
    private final List<List<Integer>> adjacency = new ArrayList<>();
    private final List<Integer> to = new ArrayList<>();
    private final List<Long> capacity = new ArrayList<>();
    private final List<Long> flow = new ArrayList<>();
    private final List<Long> cost = new ArrayList<>();

    /** Total flow and total cost of a solution. */
    public record Result(long flow, long cost) {
    }

    public MinCostFlow(int n) {
        for (int i = 0; i < n; i++) adjacency.add(new ArrayList<>());
    }

    public int size() {
        return adjacency.size();
    }

    public int addEdge(int from, int target, long cap, long edgeCost) {
        int id = to.size();
        adjacency.get(from).add(id);
        to.add(target);
        capacity.add(cap);
        flow.add(0L);
        cost.add(edgeCost);
        adjacency.get(target).add(id + 1);
        to.add(from);
        capacity.add(0L);
        flow.add(0L);
        cost.add(-edgeCost);
        return id;
    }

    public long flow(int id) {
        return flow.get(id);
    }

    public Result solve(int source, int sink) {
        return solve(source, sink, Long.MAX_VALUE);
    }

    /** Sends up to limit units from source to sink at minimum cost. */
    public Result solve(int source, int sink, long limit) {
        int n = size();
        long[] potential = new long[n];
        long[] distance = new long[n];
        Arrays.fill(distance, INFINITY);
        distance[source] = 0;
        for (int round = 0; round < n; round++) {
            boolean changed = false;
            for (int v = 0; v < n; v++) {
                if (distance[v] == INFINITY) continue;
                for (int id : adjacency.get(v)) {
                    if (residual(id) <= 0 || distance[v] + cost.get(id) >= distance[to.get(id)]) continue;
                    distance[to.get(id)] = distance[v] + cost.get(id);
                    changed = true;
                }
            }
            if (!changed) break;
        }
        for (int v = 0; v < n; v++) potential[v] = distance[v] == INFINITY ? 0 : distance[v];

        long totalFlow = 0;
        long totalCost = 0;
        int[] parentEdge = new int[n];
        while (totalFlow < limit) {
            Arrays.fill(distance, INFINITY);
            Arrays.fill(parentEdge, -1);
            distance[source] = 0;
            PriorityQueue<long[]> queue = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
            queue.add(new long[] {0, source});
            while (!queue.isEmpty()) {
                long[] top = queue.poll();
                int v = (int) top[1];
                if (top[0] != distance[v]) continue;
                for (int id : adjacency.get(v)) {
                    if (residual(id) <= 0) continue;
                    int u = to.get(id);
                    long candidate = top[0] + cost.get(id) + potential[v] - potential[u];
                    if (candidate >= distance[u]) continue;
                    distance[u] = candidate;
                    parentEdge[u] = id;
                    queue.add(new long[] {candidate, u});
                }
            }
            if (distance[sink] == INFINITY) break;
            for (int v = 0; v < n; v++) {
                if (distance[v] != INFINITY) potential[v] += distance[v];
            }
            long push = limit - totalFlow;
            for (int v = sink; v != source; v = to.get(parentEdge[v] ^ 1)) push = Math.min(push, residual(parentEdge[v]));
            for (int v = sink; v != source; v = to.get(parentEdge[v] ^ 1)) {
                flow.set(parentEdge[v], flow.get(parentEdge[v]) + push);
                flow.set(parentEdge[v] ^ 1, flow.get(parentEdge[v] ^ 1) - push);
            }
            totalFlow += push;
            totalCost += push * (potential[sink] - potential[source]);
        }
        return new Result(totalFlow, totalCost);
    }

    /** Minimum-cost perfect assignment of n workers to n jobs (cost[i][j] = worker i on job j). */
    public static long assignment(long[][] cost) {
        int n = cost.length;
        MinCostFlow f = new MinCostFlow(2 * n + 2);
        int source = 2 * n;
        int sink = 2 * n + 1;
        for (int i = 0; i < n; i++) {
            f.addEdge(source, i, 1, 0);
            f.addEdge(n + i, sink, 1, 0);
            for (int j = 0; j < n; j++) f.addEdge(i, n + j, 1, cost[i][j]);
        }
        return f.solve(source, sink).cost();
    }

    private long residual(int id) {
        return capacity.get(id) - flow.get(id);
    }
}
