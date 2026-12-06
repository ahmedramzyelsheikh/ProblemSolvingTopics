package algorithms.flows;

import java.util.ArrayList;
import java.util.List;
import java.util.OptionalLong;

/**
 * Flows where every edge must carry between low and high units. Reduction: send low on every edge for free, record the
 * imbalance at each vertex, and let a plain max flow from a new source S' to a new sink T' repair it; the bounds are
 * satisfiable exactly when that flow saturates S'.
 */
public final class FlowWithDemands {

    private enum Goal { FEASIBLE, MAXIMUM, MINIMUM }

    private record Edge(int from, int to, long low, long high) {
    }

    private final int n;
    private final List<Edge> edges = new ArrayList<>();
    private final List<Long> flow = new ArrayList<>();

    public FlowWithDemands(int n) {
        this.n = n;
    }

    public int addEdge(int from, int to, long low, long high) {
        edges.add(new Edge(from, to, low, high));
        flow.add(0L);
        return edges.size() - 1;
    }

    /** Flow on edge i (including its lower bound) after the last successful call. */
    public long flow(int i) {
        return flow.get(i);
    }

    public boolean feasibleCirculation() {
        return solve(-1, -1, Goal.FEASIBLE).isPresent();
    }

    /** The largest s → t flow within the bounds, or empty if no feasible flow exists. */
    public OptionalLong maxFlow(int source, int sink) {
        return solve(source, sink, Goal.MAXIMUM);
    }

    /** The smallest non-negative s → t flow within the bounds, or empty if no feasible flow exists. */
    public OptionalLong minFlow(int source, int sink) {
        return solve(source, sink, Goal.MINIMUM);
    }

    private OptionalLong solve(int source, int sink, Goal goal) {
        int superSource = n;
        int superSink = n + 1;
        FlowNetwork g = new FlowNetwork(n + 2);
        long[] excess = new long[n];
        int[] ids = new int[edges.size()];
        long infinity = 1;
        for (int i = 0; i < edges.size(); i++) {
            Edge e = edges.get(i);
            if (e.low() > e.high()) return OptionalLong.empty();
            ids[i] = g.addEdge(e.from(), e.to(), e.high() - e.low());
            excess[e.to()] += e.low();
            excess[e.from()] -= e.low();
            infinity += e.high();
        }
        long required = 0;
        for (int v = 0; v < n; v++) {
            if (excess[v] > 0) {
                g.addEdge(superSource, v, excess[v]);
                required += excess[v];
            } else if (excess[v] < 0) {
                g.addEdge(v, superSink, -excess[v]);
            }
        }
        int back = goal == Goal.FEASIBLE ? -1 : g.addEdge(sink, source, infinity);
        if (Dinic.run(g, superSource, superSink) != required) return OptionalLong.empty();
        long value = 0;
        if (back >= 0) {
            value = g.flow(back);
            g.push(back, -value);
            if (goal == Goal.MAXIMUM) {
                value += Dinic.run(g, source, sink);
            } else {
                g.push(back, g.capacity(back));
                value -= new Dinic(g).maxFlow(sink, source, value);
            }
        }
        for (int i = 0; i < edges.size(); i++) flow.set(i, edges.get(i).low() + g.flow(ids[i]));
        return OptionalLong.of(value);
    }
}
