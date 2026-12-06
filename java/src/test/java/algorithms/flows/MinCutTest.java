package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MinCutTest {

    @Test
    void valueSidesAndEdges() {
        Random random = new Random(11201);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 2 + random.nextInt(7);
            List<FlowTestHelpers.Edge> edges = FlowTestHelpers.randomEdges(random, n, random.nextInt(16), 6);
            FlowNetwork g = new FlowNetwork(n);
            for (FlowTestHelpers.Edge e : edges) g.addEdge(e.u(), e.v(), e.c());
            MinCut.Cut cut = MinCut.find(g, 0, n - 1);
            assertEquals(FlowTestHelpers.bruteMinCut(n, edges, 0, n - 1), cut.value());
            assertTrue(cut.sourceSide()[0]);
            assertFalse(cut.sourceSide()[n - 1]);
            long total = 0;
            for (int id : cut.edges()) {
                assertEquals(g.capacity(id), g.flow(id));
                total += g.capacity(id);
            }
            assertEquals(cut.value(), total);
        }
    }

    @Test
    void closureEqualsTheBestClosedSubset() {
        MinCut.Closure example = MinCut.maxWeightClosure(new long[] {5, -3, 4, -6}, List.of(new int[] {0, 1}, new int[] {2, 3}));
        assertEquals(2, example.value());
        assertArrayEquals(new boolean[] {true, true, false, false}, example.chosen());
        Random random = new Random(11202);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(9);
            long[] weight = new long[n];
            for (int v = 0; v < n; v++) weight[v] = random.nextInt(21) - 10;
            List<int[]> dependencies = new ArrayList<>();
            int m = random.nextInt(12);
            for (int i = 0; i < m; i++) dependencies.add(new int[] {random.nextInt(n), random.nextInt(n)});
            long best = 0;
            for (int mask = 0; mask < (1 << n); mask++) {
                boolean closed = true;
                for (int[] d : dependencies) closed &= (mask >> d[0] & 1) == 0 || (mask >> d[1] & 1) == 1;
                if (!closed) continue;
                long total = 0;
                for (int v = 0; v < n; v++) {
                    if ((mask >> v & 1) == 1) total += weight[v];
                }
                best = Math.max(best, total);
            }
            MinCut.Closure closure = MinCut.maxWeightClosure(weight, dependencies);
            assertEquals(best, closure.value());
            long total = 0;
            for (int v = 0; v < n; v++) {
                if (closure.chosen()[v]) total += weight[v];
            }
            assertEquals(closure.value(), total);
            for (int[] d : dependencies) assertTrue(!closure.chosen()[d[0]] || closure.chosen()[d[1]]);
        }
    }
}
