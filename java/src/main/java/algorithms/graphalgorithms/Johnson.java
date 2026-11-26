package algorithms.graphalgorithms;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Optional;

public final class Johnson {

    private Johnson() {
    }

    public static Optional<long[]> potentials(int n, List<Edge> edges) {
        List<Edge> extended = new ArrayList<>(edges);
        for (int v = 0; v < n; v++) extended.add(new Edge(n, v, 0));
        BellmanFord.Result result = BellmanFord.run(n + 1, extended, n);
        if (result.negativeCycle()) return Optional.empty();
        return Optional.of(Arrays.copyOf(result.distance(), n));
    }

    public static Optional<long[][]> allPairs(int n, List<Edge> edges) {
        Optional<long[]> potential = potentials(n, edges);
        if (potential.isEmpty()) return Optional.empty();
        long[] h = potential.get();
        List<Edge> reweighted = new ArrayList<>();
        for (Edge e : edges) reweighted.add(new Edge(e.from(), e.to(), e.weight() + h[e.from()] - h[e.to()]));
        var graph = Weighted.graph(n, reweighted, true);
        long[][] distance = new long[n][];
        for (int s = 0; s < n; s++) {
            long[] row = Dijkstra.run(graph, s).distance();
            for (int v = 0; v < n; v++) if (row[v] != Weighted.UNREACHABLE) row[v] += h[v] - h[s];
            distance[s] = row;
        }
        return Optional.of(distance);
    }
}
