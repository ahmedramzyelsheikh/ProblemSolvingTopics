package algorithms.graphalgorithms;

import static algorithms.graphalgorithms.WeightedTestSupport.INF;
import static algorithms.graphalgorithms.WeightedTestSupport.MINUS_INF;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.HashSet;
import java.util.List;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BellmanFordTest {

    @Test
    void distancesAndNegativeCycles() {
        List<Edge> edges = List.of(new Edge(0, 1, 4), new Edge(0, 2, 5), new Edge(1, 2, -3), new Edge(2, 3, 2), new Edge(3, 4, -1), new Edge(4, 3, -2),
                new Edge(5, 0, 1));
        var r = BellmanFord.run(6, edges, 0);
        assertTrue(r.negativeCycle());
        assertArrayEquals(new long[] {0, 4, 1, MINUS_INF, MINUS_INF, INF}, r.distance());
        assertFalse(BellmanFord.run(3, List.of(new Edge(0, 1, -5), new Edge(1, 2, 3)), 0).negativeCycle());
        assertTrue(BellmanFord.findNegativeCycle(3, List.of(new Edge(0, 1, 1), new Edge(1, 2, 1))).isEmpty());
        assertEquals(Optional.of(List.of(0)), BellmanFord.findNegativeCycle(1, List.of(new Edge(0, 0, -1))));
        Random random = new Random(602);
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 1 + random.nextInt(9);
            List<Edge> edgesR = WeightedTestSupport.randomEdges(n, random.nextInt(18), -4, 10, random);
            boolean[] negative = WeightedTestSupport.onNegativeCycle(n, edgesR);
            boolean[][] reach = WeightedTestSupport.reachability(n, edgesR);
            long[][] relaxed = WeightedTestSupport.relaxAllPairs(n, edgesR);
            int s = random.nextInt(n);
            var result = BellmanFord.run(n, edgesR, s);
            boolean any = false;
            boolean exists = false;
            for (int v = 0; v < n; v++) {
                exists |= negative[v];
                boolean minusInfinity = false;
                for (int k = 0; k < n; k++) if (negative[k] && reach[s][k] && reach[k][v]) minusInfinity = true;
                any |= minusInfinity;
                long expected = minusInfinity ? MINUS_INF : !reach[s][v] ? INF : relaxed[s][v];
                assertEquals(expected, result.distance()[v]);
            }
            assertEquals(any, result.negativeCycle());
            var cycle = BellmanFord.findNegativeCycle(n, edgesR);
            assertEquals(exists, cycle.isPresent());
            if (cycle.isEmpty()) continue;
            List<Integer> c = cycle.get();
            assertEquals(c.size(), new HashSet<>(c).size());
            long total = 0;
            for (int i = 0; i < c.size(); i++) {
                long w = WeightedTestSupport.cheapest(edgesR, c.get(i), c.get((i + 1) % c.size()));
                assertNotEquals(INF, w);
                total += w;
            }
            assertTrue(total < 0);
        }
    }
}
