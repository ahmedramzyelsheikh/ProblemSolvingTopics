package algorithms.graphalgorithms;

import static algorithms.graphalgorithms.WeightedTestSupport.INF;
import static algorithms.graphalgorithms.WeightedTestSupport.MINUS_INF;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class FloydWarshallTest {

    @Test
    void matchesBellmanFordFromEverySource() {
        var pairs = FloydWarshall.run(4, List.of(new Edge(0, 1, 3), new Edge(1, 2, -2), new Edge(0, 2, 4), new Edge(2, 3, 1)));
        assertEquals(2, pairs.distance()[0][3]);
        assertEquals(List.of(0, 1, 2, 3), FloydWarshall.path(pairs, 0, 3));
        assertEquals(INF, pairs.distance()[3][0]);
        var negative = FloydWarshall.run(3, List.of(new Edge(0, 1, 1), new Edge(1, 1, -1), new Edge(1, 2, 1)));
        assertEquals(MINUS_INF, negative.distance()[0][2]);
        assertEquals(INF, negative.distance()[2][0]);
        Random random = new Random(603);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(9);
            List<Edge> edges = WeightedTestSupport.randomEdges(n, random.nextInt(20), -3, 10, random);
            var all = FloydWarshall.run(n, edges);
            for (int s = 0; s < n; s++) {
                assertArrayEquals(BellmanFord.run(n, edges, s).distance(), all.distance()[s]);
                for (int t = 0; t < n; t++) {
                    List<Integer> path = FloydWarshall.path(all, s, t);
                    long d = all.distance()[s][t];
                    if (d == INF || d == MINUS_INF) {
                        assertTrue(path.isEmpty());
                        continue;
                    }
                    long total = 0;
                    for (int i = 1; i < path.size(); i++) total += WeightedTestSupport.cheapest(edges, path.get(i - 1), path.get(i));
                    assertEquals(d, total);
                }
            }
            boolean[][] adjacency = new boolean[n][n];
            for (Edge e : edges) adjacency[e.from()][e.to()] = true;
            boolean[][] expected = WeightedTestSupport.reachability(n, edges);
            boolean[][] got = FloydWarshall.transitiveClosure(adjacency);
            for (int i = 0; i < n; i++) assertArrayEquals(expected[i], got[i]);
        }
    }
}
