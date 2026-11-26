package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BipartiteTest {

    @Test
    void colouringOrOddCycle() {
        var square = Bipartite.check(GraphBuilder.fromEdges(4, new int[][] {{0, 1}, {1, 2}, {2, 3}, {3, 0}}, false));
        assertTrue(square.bipartite());
        assertArrayEquals(new int[] {0, 1, 0, 1}, square.colour());
        var pentagon = Bipartite.check(GraphBuilder.fromEdges(5, new int[][] {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}}, false));
        assertFalse(pentagon.bipartite());
        assertEquals(5, pentagon.oddCycle().size());
        assertEquals(List.of(0), Bipartite.check(GraphBuilder.fromEdges(1, new int[][] {{0, 0}}, false)).oddCycle());
        Random random = new Random(509);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(10);
            int[][] edges = GraphTestSupport.randomEdges(n, random.nextInt(14), random);
            var g = GraphBuilder.fromEdges(n, edges, false);
            boolean expected = false;
            for (int mask = 0; mask < (1 << n) && !expected; mask++) {
                boolean ok = true;
                for (int[] e : edges) ok &= ((mask >> e[0]) & 1) != ((mask >> e[1]) & 1);
                expected = ok;
            }
            var r = Bipartite.check(g);
            assertEquals(expected, r.bipartite());
            if (r.bipartite()) {
                for (int[] e : edges) assertNotEquals(r.colour()[e[0]], r.colour()[e[1]]);
                continue;
            }
            List<Integer> c = r.oddCycle();
            assertEquals(1, c.size() % 2);
            assertEquals(c.size(), new HashSet<>(c).size());
            for (int i = 0; i < c.size(); i++) assertTrue(GraphTestSupport.hasEdge(g, c.get(i), c.get((i + 1) % c.size())));
        }
    }
}
