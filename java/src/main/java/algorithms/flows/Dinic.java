package algorithms.flows;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/**
 * Dinic: BFS builds the level graph, DFS with per-vertex edge pointers pushes a blocking flow. O(V²E) in general,
 * O(E√V) on unit-capacity networks. Adds to the flow already in g.
 */
public final class Dinic {

    private final FlowNetwork g;
    private final int[] level;
    private final int[] next;

    public Dinic(FlowNetwork g) {
        this.g = g;
        level = new int[g.size()];
        next = new int[g.size()];
    }

    /** Level of every vertex in the last BFS (−1 = unreachable). */
    public int[] levels() {
        return level.clone();
    }

    public long maxFlow(int source, int sink) {
        return maxFlow(source, sink, Long.MAX_VALUE);
    }

    public long maxFlow(int source, int sink, long limit) {
        long total = 0;
        while (total < limit && buildLevels(source, sink)) {
            Arrays.fill(next, 0);
            while (total < limit) {
                long pushed = push(source, sink, limit - total);
                if (pushed == 0) break;
                total += pushed;
            }
        }
        return total;
    }

    public static long run(FlowNetwork g, int source, int sink) {
        return new Dinic(g).maxFlow(source, sink);
    }

    /** Maximum set of edge-disjoint source → sink paths (each directed edge {u, v} used at most once). */
    public static List<List<Integer>> edgeDisjointPaths(int n, List<int[]> edges, int source, int sink) {
        FlowNetwork g = new FlowNetwork(n);
        for (int[] e : edges) g.addEdge(e[0], e[1], 1);
        run(g, source, sink);
        List<List<Integer>> paths = new ArrayList<>();
        for (EdmondsKarp.PathFlow p : EdmondsKarp.decompose(g, source, sink)) {
            for (long k = 0; k < p.amount(); k++) paths.add(p.path());
        }
        return paths;
    }

    private boolean buildLevels(int source, int sink) {
        Arrays.fill(level, -1);
        level[source] = 0;
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        queue.add(source);
        while (!queue.isEmpty()) {
            int v = queue.poll();
            for (int id : g.out(v)) {
                if (g.residual(id) <= 0 || level[g.to(id)] >= 0) continue;
                level[g.to(id)] = level[v] + 1;
                queue.add(g.to(id));
            }
        }
        return level[sink] >= 0;
    }

    private long push(int v, int sink, long amount) {
        if (v == sink) return amount;
        List<Integer> edges = g.out(v);
        for (; next[v] < edges.size(); next[v]++) {
            int id = edges.get(next[v]);
            int u = g.to(id);
            if (level[u] != level[v] + 1 || g.residual(id) <= 0) continue;
            long got = push(u, sink, Math.min(amount, g.residual(id)));
            if (got <= 0) continue;
            g.push(id, got);
            return got;
        }
        return 0;
    }
}
