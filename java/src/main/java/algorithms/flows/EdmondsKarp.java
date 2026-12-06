package algorithms.flows;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class EdmondsKarp {

    /** One source → sink path of a flow decomposition. */
    public record PathFlow(long amount, List<Integer> path) {
    }

    private EdmondsKarp() {
    }

    /** Augments along shortest residual paths (BFS), O(V·E²). Returns the flow added to g. */
    public static long maxFlow(FlowNetwork g, int source, int sink) {
        long total = 0;
        int[] parentEdge = new int[g.size()];
        while (true) {
            Arrays.fill(parentEdge, -1);
            boolean[] seen = new boolean[g.size()];
            seen[source] = true;
            ArrayDeque<Integer> queue = new ArrayDeque<>();
            queue.add(source);
            while (!queue.isEmpty() && !seen[sink]) {
                int v = queue.poll();
                for (int id : g.out(v)) {
                    int u = g.to(id);
                    if (seen[u] || g.residual(id) <= 0) continue;
                    seen[u] = true;
                    parentEdge[u] = id;
                    queue.add(u);
                }
            }
            if (!seen[sink]) break;
            long bottleneck = Long.MAX_VALUE;
            for (int v = sink; v != source; v = g.from(parentEdge[v])) bottleneck = Math.min(bottleneck, g.residual(parentEdge[v]));
            for (int v = sink; v != source; v = g.from(parentEdge[v])) g.push(parentEdge[v], bottleneck);
            total += bottleneck;
        }
        return total;
    }

    /** Splits the flow leaving source into source → sink paths with amounts (cycles are ignored). */
    public static List<PathFlow> decompose(FlowNetwork g, int source, int sink) {
        long[] remaining = new long[g.edgeCount()];
        for (int id = 0; id < g.edgeCount(); id += 2) remaining[id] = Math.max(0, g.flow(id));
        List<PathFlow> paths = new ArrayList<>();
        while (source != sink) {
            int[] parentEdge = new int[g.size()];
            Arrays.fill(parentEdge, -1);
            boolean[] seen = new boolean[g.size()];
            seen[source] = true;
            ArrayDeque<Integer> stack = new ArrayDeque<>();
            stack.push(source);
            while (!stack.isEmpty() && !seen[sink]) {
                int v = stack.pop();
                for (int id : g.out(v)) {
                    if (id % 2 != 0 || remaining[id] <= 0 || seen[g.to(id)]) continue;
                    seen[g.to(id)] = true;
                    parentEdge[g.to(id)] = id;
                    stack.push(g.to(id));
                }
            }
            if (!seen[sink]) break;
            long amount = Long.MAX_VALUE;
            List<Integer> path = new ArrayList<>(List.of(sink));
            for (int v = sink; v != source; v = g.from(parentEdge[v])) {
                amount = Math.min(amount, remaining[parentEdge[v]]);
                path.add(g.from(parentEdge[v]));
            }
            for (int v = sink; v != source; v = g.from(parentEdge[v])) remaining[parentEdge[v]] -= amount;
            Collections.reverse(path);
            paths.add(new PathFlow(amount, path));
        }
        return paths;
    }
}
