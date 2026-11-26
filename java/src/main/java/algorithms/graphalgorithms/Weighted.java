package algorithms.graphalgorithms;

import java.util.ArrayList;
import java.util.List;

public final class Weighted {

    public static final long UNREACHABLE = Long.MAX_VALUE;
    public static final long NEGATIVE_INFINITY = Long.MIN_VALUE;

    public record Edge(int from, int to, long weight) {
    }

    public record Arc(int to, long weight) {
    }

    private Weighted() {
    }

    public static List<List<Arc>> graph(int n, List<Edge> edges, boolean directed) {
        List<List<Arc>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (Edge e : edges) {
            if (e.from() < 0 || e.from() >= n || e.to() < 0 || e.to() >= n) throw new IndexOutOfBoundsException("vertex out of range");
            graph.get(e.from()).add(new Arc(e.to(), e.weight()));
            if (!directed) graph.get(e.to()).add(new Arc(e.from(), e.weight()));
        }
        return graph;
    }
}
