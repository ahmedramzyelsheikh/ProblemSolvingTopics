package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DepthFirstSearchTest {

    @Test
    void timesNestAndComponentsMatchReachability() {
        var graph = GraphBuilder.fromEdges(5, new int[][] {{0, 1}, {1, 2}, {0, 3}}, true);
        var result = DepthFirstSearch.run(graph);
        assertEquals(List.of(0, 1, 2, 3, 4), result.preorder());
        assertEquals(List.of(2, 1, 3, 0, 4), result.postorder());
        assertArrayEquals(new int[] {0, 1, 2, 5, 8}, result.tin());
        assertArrayEquals(new int[] {7, 4, 3, 6, 9}, result.tout());
        var components = DepthFirstSearch.connectedComponents(GraphBuilder.fromEdges(5, new int[][] {{0, 1}, {3, 4}}, false));
        assertEquals(3, components.count());
        assertArrayEquals(new int[] {0, 0, 1, 2, 2}, components.id());
        Random random = new Random(503);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(25);
            int[][] edges = GraphTestSupport.randomEdges(n, random.nextInt(40), random);
            var g = GraphBuilder.fromEdges(n, edges, true);
            var r = DepthFirstSearch.run(g);
            assertEquals(n, r.preorder().size());
            assertEquals(n, r.postorder().size());
            for (int v = 0; v < n; v++) {
                assertTrue(r.tin()[v] < r.tout()[v]);
                int p = r.parent()[v];
                if (p == -1) continue;
                assertTrue(GraphTestSupport.hasEdge(g, p, v));
                assertTrue(r.tin()[p] < r.tin()[v] && r.tout()[v] < r.tout()[p]);
            }
            for (int[] e : edges) assertFalse(r.tin()[e[1]] > r.tout()[e[0]]);
            var undirected = GraphBuilder.fromEdges(n, edges, false);
            var c = DepthFirstSearch.connectedComponents(undirected);
            int[][] du = GraphTestSupport.floydWarshall(undirected);
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++) assertEquals(du[u][v] != -1, c.id()[u] == c.id()[v]);
            assertEquals(Arrays.stream(c.id()).max().orElse(-1) + 1, c.count());
        }
    }
}
