package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

final class FlowTestHelpers {

    record Edge(int u, int v, long c) {
    }

    private FlowTestHelpers() {
    }

    static List<Edge> randomEdges(Random random, int n, int m, int maxCapacity) {
        List<Edge> edges = new ArrayList<>();
        for (int i = 0; i < m; i++) edges.add(new Edge(random.nextInt(n), random.nextInt(n), random.nextInt(maxCapacity + 1)));
        return edges;
    }

    /** Max-flow min-cut: the cheapest set S with source ∈ S and sink ∉ S. */
    static long bruteMinCut(int n, List<Edge> edges, int source, int sink) {
        long best = Long.MAX_VALUE;
        for (int mask = 0; mask < (1 << n); mask++) {
            if ((mask >> source & 1) == 0 || (mask >> sink & 1) == 1) continue;
            long cut = 0;
            for (Edge e : edges) {
                if ((mask >> e.u() & 1) == 1 && (mask >> e.v() & 1) == 0) cut += e.c();
            }
            best = Math.min(best, cut);
        }
        return best;
    }

    static void checkValidFlow(FlowNetwork g, int source, int sink, long value) {
        long[] balance = new long[g.size()];
        for (int id = 0; id < g.edgeCount(); id += 2) {
            assertTrue(g.flow(id) >= 0 && g.flow(id) <= g.capacity(id));
            balance[g.from(id)] -= g.flow(id);
            balance[g.to(id)] += g.flow(id);
        }
        for (int v = 0; v < g.size(); v++) {
            long expected = v == source ? -value : v == sink ? value : 0;
            assertEquals(expected, balance[v]);
        }
    }
}
