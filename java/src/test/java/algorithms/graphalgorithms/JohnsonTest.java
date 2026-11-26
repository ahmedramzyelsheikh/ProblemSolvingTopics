package algorithms.graphalgorithms;

import static algorithms.graphalgorithms.WeightedTestSupport.MINUS_INF;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class JohnsonTest {

    @Test
    void matchesFloydWarshall() {
        List<Edge> edges = List.of(new Edge(0, 1, -2), new Edge(1, 2, 3), new Edge(0, 2, 2), new Edge(2, 0, 1));
        long[] h = Johnson.potentials(3, edges).orElseThrow();
        for (Edge e : edges) assertTrue(e.weight() + h[e.from()] - h[e.to()] >= 0);
        assertEquals(-1, Johnson.allPairs(3, edges).orElseThrow()[2][1]);
        assertTrue(Johnson.allPairs(2, List.of(new Edge(0, 1, -3), new Edge(1, 0, 2))).isEmpty());
        Random random = new Random(604);
        int compared = 0;
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 1 + random.nextInt(10);
            List<Edge> edgesR = WeightedTestSupport.randomEdges(n, random.nextInt(20), -3, 12, random);
            long[][] expected = FloydWarshall.run(n, edgesR).distance();
            boolean negative = false;
            for (long[] row : expected) for (long x : row) negative |= x == MINUS_INF;
            var got = Johnson.allPairs(n, edgesR);
            assertEquals(!negative, got.isPresent());
            if (got.isEmpty()) continue;
            for (int s = 0; s < n; s++) assertArrayEquals(expected[s], got.get()[s]);
            compared++;
        }
        assertTrue(compared > 100);
    }
}
