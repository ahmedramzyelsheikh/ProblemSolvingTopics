package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class CycleDetectionTest {

    @Test
    void directedCyclesExistExactlyWhenFound() {
        assertEquals(Optional.of(List.of(0, 1, 2)), CycleDetection.findDirected(GraphBuilder.fromEdges(3, new int[][] {{0, 1}, {1, 2}, {2, 0}}, true)));
        assertEquals(Optional.of(List.of(1)), CycleDetection.findDirected(GraphBuilder.fromEdges(2, new int[][] {{1, 1}}, true)));
        assertTrue(CycleDetection.findDirected(GraphBuilder.fromEdges(3, new int[][] {{0, 1}, {0, 2}, {1, 2}}, true)).isEmpty());
        Random random = new Random(507);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(15);
            var g = GraphBuilder.fromEdges(n, GraphTestSupport.randomEdges(n, random.nextInt(20), random), true);
            var cycle = CycleDetection.findDirected(g);
            assertEquals(GraphTestSupport.hasCycle(g), cycle.isPresent());
            if (cycle.isEmpty()) continue;
            List<Integer> c = cycle.get();
            assertEquals(c.size(), new HashSet<>(c).size());
            for (int i = 0; i < c.size(); i++) assertTrue(GraphTestSupport.hasEdge(g, c.get(i), c.get((i + 1) % c.size())));
        }
    }

    @Test
    void undirectedCyclesIncludingLoopsAndParallelEdges() {
        assertTrue(CycleDetection.findUndirected(3, new int[][] {{0, 1}, {1, 2}}).isEmpty());
        assertEquals(2, CycleDetection.findUndirected(2, new int[][] {{0, 1}, {1, 0}}).orElseThrow().size());
        assertEquals(Optional.of(List.of(1)), CycleDetection.findUndirected(2, new int[][] {{1, 1}}));
        Random random = new Random(508);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(15);
            int[][] edges = GraphTestSupport.randomEdges(n, random.nextInt(16), random);
            var components = DepthFirstSearch.connectedComponents(GraphBuilder.fromEdges(n, edges, false));
            boolean expected = edges.length > n - components.count();
            var cycle = CycleDetection.findUndirected(n, edges);
            assertEquals(expected, cycle.isPresent());
            if (cycle.isEmpty()) continue;
            List<Integer> c = cycle.get();
            assertEquals(c.size(), new HashSet<>(c).size());
            List<Long> available = new ArrayList<>();
            for (int[] e : edges) available.add((long) Math.min(e[0], e[1]) * 100 + Math.max(e[0], e[1]));
            for (int i = 0; i < c.size(); i++) {
                int u = c.get(i);
                int v = c.get((i + 1) % c.size());
                assertTrue(available.remove(Long.valueOf((long) Math.min(u, v) * 100 + Math.max(u, v))));
            }
        }
    }
}
