package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.OptionalLong;
import java.util.Random;
import org.junit.jupiter.api.Test;

class FlowWithDemandsTest {

    private record Bounded(int from, int to, long low, long high) {
    }

    private static final class BruteResult {
        boolean feasible;
        long minimum = Long.MAX_VALUE;
        long maximum = Long.MIN_VALUE;
    }

    private static BruteResult brute(int n, List<Bounded> edges, int source, int sink) {
        BruteResult result = new BruteResult();
        search(n, edges, source, sink, new long[edges.size()], 0, result);
        return result;
    }

    private static void search(int n, List<Bounded> edges, int source, int sink, long[] value, int i, BruteResult result) {
        if (i == edges.size()) {
            long[] balance = new long[n];
            for (int k = 0; k < edges.size(); k++) {
                balance[edges.get(k).from()] -= value[k];
                balance[edges.get(k).to()] += value[k];
            }
            for (int v = 0; v < n; v++) {
                if (v != source && v != sink && balance[v] != 0) return;
            }
            long flow = sink >= 0 ? balance[sink] : 0;
            if (source >= 0 && (balance[source] != -flow || flow < 0)) return;
            result.feasible = true;
            result.minimum = Math.min(result.minimum, flow);
            result.maximum = Math.max(result.maximum, flow);
            return;
        }
        for (long x = edges.get(i).low(); x <= edges.get(i).high(); x++) {
            value[i] = x;
            search(n, edges, source, sink, value, i + 1, result);
        }
    }

    private static void checkFlows(FlowWithDemands f, int n, List<Bounded> edges, int source, int sink, long value) {
        long[] balance = new long[n];
        for (int k = 0; k < edges.size(); k++) {
            long x = f.flow(k);
            assertTrue(x >= edges.get(k).low() && x <= edges.get(k).high());
            balance[edges.get(k).from()] -= x;
            balance[edges.get(k).to()] += x;
        }
        for (int v = 0; v < n; v++) {
            long expected = v == sink ? value : v == source ? -value : 0;
            assertEquals(expected, balance[v]);
        }
    }

    private static FlowWithDemands make(int n, List<Bounded> edges) {
        FlowWithDemands f = new FlowWithDemands(n);
        for (Bounded e : edges) f.addEdge(e.from(), e.to(), e.low(), e.high());
        return f;
    }

    @Test
    void matchesBruteForce() {
        Random random = new Random(11601);
        int feasibleSeen = 0;
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 2 + random.nextInt(3);
            int m = random.nextInt(6);
            List<Bounded> edges = new ArrayList<>();
            for (int i = 0; i < m; i++) {
                long low = random.nextInt(3);
                edges.add(new Bounded(random.nextInt(n), random.nextInt(n), low, low + random.nextInt(3)));
            }
            FlowWithDemands circulation = make(n, edges);
            BruteResult c = brute(n, edges, -1, -1);
            assertEquals(c.feasible, circulation.feasibleCirculation());
            if (c.feasible) checkFlows(circulation, n, edges, -1, -1, 0);

            BruteResult st = brute(n, edges, 0, n - 1);
            FlowWithDemands maximum = make(n, edges);
            OptionalLong best = maximum.maxFlow(0, n - 1);
            FlowWithDemands minimum = make(n, edges);
            OptionalLong least = minimum.minFlow(0, n - 1);
            assertEquals(st.feasible, best.isPresent());
            assertEquals(st.feasible, least.isPresent());
            if (!st.feasible) continue;
            feasibleSeen++;
            assertEquals(st.maximum, best.getAsLong());
            assertEquals(st.minimum, least.getAsLong());
            checkFlows(maximum, n, edges, 0, n - 1, best.getAsLong());
            checkFlows(minimum, n, edges, 0, n - 1, least.getAsLong());
        }
        assertTrue(feasibleSeen > 50);
    }
}
