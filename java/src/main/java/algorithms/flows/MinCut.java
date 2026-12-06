package algorithms.flows;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class MinCut {

    /** The cut value, the source side (residual reachable set) and the forward edges that cross it. */
    public record Cut(long value, boolean[] sourceSide, List<Integer> edges) {
    }

    /** The best closure weight and the chosen items. */
    public record Closure(long value, boolean[] chosen) {
    }

    private MinCut() {
    }

    /** Minimum s–t cut: max flow, then the residual reachable set S; the cut is every edge S → V \ S. */
    public static Cut find(FlowNetwork g, int source, int sink) {
        Dinic solver = new Dinic(g);
        long value = solver.maxFlow(source, sink);
        int[] levels = solver.levels();
        boolean[] side = new boolean[g.size()];
        for (int v = 0; v < g.size(); v++) side[v] = levels[v] >= 0;
        List<Integer> edges = new ArrayList<>();
        for (int id = 0; id < g.edgeCount(); id += 2) {
            if (side[g.from(id)] && !side[g.to(id)]) edges.add(id);
        }
        return new Cut(value, side, edges);
    }

    /**
     * Maximum-weight closure (project selection): the best total weight of a set in which choosing a forces choosing b
     * for every dependency {a, b}.
     */
    public static Closure maxWeightClosure(long[] weight, List<int[]> dependencies) {
        int n = weight.length;
        int source = n;
        int sink = n + 1;
        FlowNetwork g = new FlowNetwork(n + 2);
        long positive = 0;
        long infinity = 1;
        for (long w : weight) infinity += Math.abs(w);
        for (int v = 0; v < n; v++) {
            if (weight[v] > 0) {
                g.addEdge(source, v, weight[v]);
                positive += weight[v];
            } else if (weight[v] < 0) {
                g.addEdge(v, sink, -weight[v]);
            }
        }
        for (int[] d : dependencies) g.addEdge(d[0], d[1], infinity);
        Cut cut = find(g, source, sink);
        return new Closure(positive - cut.value(), Arrays.copyOf(cut.sourceSide(), n));
    }
}
