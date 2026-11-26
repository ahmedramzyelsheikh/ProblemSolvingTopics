package algorithms.graphalgorithms;

import static algorithms.graphalgorithms.WeightedTestSupport.INF;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.graphalgorithms.Weighted.Edge;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DijkstraTest {

    @Test
    void matchesRelaxation() {
        List<Edge> edges = List.of(new Edge(0, 1, 4), new Edge(0, 2, 1), new Edge(2, 1, 2), new Edge(1, 3, 1), new Edge(2, 3, 5));
        var paths = Dijkstra.run(Weighted.graph(5, edges, true), 0);
        assertArrayEquals(new long[] {0, 3, 1, 4, INF}, paths.distance());
        assertEquals(List.of(0, 2, 1, 3), Dijkstra.pathTo(paths, 3));
        assertTrue(Dijkstra.pathTo(paths, 4).isEmpty());
        assertThrows(IllegalArgumentException.class, () -> Dijkstra.run(Weighted.graph(2, List.of(new Edge(0, 1, -1)), true), 0));
        Random random = new Random(601);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(20);
            List<Edge> edgesR = WeightedTestSupport.randomEdges(n, random.nextInt(60), 0, 20, random);
            boolean directed = random.nextBoolean();
            List<Edge> all = new ArrayList<>(edgesR);
            if (!directed) for (Edge e : edgesR) all.add(new Edge(e.to(), e.from(), e.weight()));
            long[][] expected = WeightedTestSupport.relaxAllPairs(n, all);
            long[][] matrix = new long[n][n];
            for (long[] row : matrix) Arrays.fill(row, INF);
            for (Edge e : all) matrix[e.from()][e.to()] = Math.min(matrix[e.from()][e.to()], e.weight());
            int s = random.nextInt(n);
            var r = Dijkstra.run(Weighted.graph(n, edgesR, directed), s);
            assertArrayEquals(expected[s], r.distance());
            assertArrayEquals(expected[s], Dijkstra.dense(matrix, s));
            for (int v = 0; v < n; v++) {
                List<Integer> path = Dijkstra.pathTo(r, v);
                if (r.distance()[v] == INF) {
                    assertTrue(path.isEmpty());
                    continue;
                }
                assertEquals(s, path.get(0));
                long total = 0;
                for (int i = 1; i < path.size(); i++) total += matrix[path.get(i - 1)][path.get(i)];
                assertEquals(r.distance()[v], total);
            }
        }
    }
}
