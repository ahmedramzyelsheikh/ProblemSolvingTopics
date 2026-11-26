package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BreadthFirstSearchTest {

    @Test
    void distancesPathsAndOrigins() {
        var graph = GraphBuilder.fromEdges(6, new int[][] {{0, 1}, {1, 2}, {0, 3}, {3, 2}, {2, 4}}, false);
        var result = BreadthFirstSearch.run(graph, 0);
        assertArrayEquals(new int[] {0, 1, 2, 1, 3, -1}, result.distance());
        assertEquals(4, BreadthFirstSearch.reconstructPath(result, 4).size());
        assertTrue(BreadthFirstSearch.reconstructPath(result, 5).isEmpty());
        var multi = BreadthFirstSearch.multiSource(graph, new int[] {0, 4});
        assertArrayEquals(new int[] {0, 1, 1, 1, 0, -1}, multi.distance());
        assertEquals(4, multi.origin()[2]);
        Random random = new Random(502);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(25);
            var g = GraphBuilder.fromEdges(n, GraphTestSupport.randomEdges(n, random.nextInt(50), random), random.nextBoolean());
            int[][] d = GraphTestSupport.floydWarshall(g);
            int[] sources = new int[1 + random.nextInt(3)];
            for (int i = 0; i < sources.length; i++) sources[i] = random.nextInt(n);
            var r = BreadthFirstSearch.multiSource(g, sources);
            for (int v = 0; v < n; v++) {
                int best = -1;
                for (int s : sources) if (d[s][v] != -1 && (best == -1 || d[s][v] < best)) best = d[s][v];
                assertEquals(best, r.distance()[v]);
                if (best == -1) continue;
                assertEquals(best, d[r.origin()[v]][v]);
                List<Integer> path = BreadthFirstSearch.reconstructPath(r, v);
                assertEquals(best + 1, path.size());
                assertEquals(r.origin()[v], path.get(0));
                for (int i = 1; i < path.size(); i++) assertTrue(GraphTestSupport.hasEdge(g, path.get(i - 1), path.get(i)));
            }
        }
    }
}
