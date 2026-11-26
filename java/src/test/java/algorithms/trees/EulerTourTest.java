package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class EulerTourTest {

    @Test
    void subtreesBecomeRanges() {
        var adjacency = TreeTraversal.adjacencyFromEdges(6, new int[][] {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}});
        EulerTour tour = EulerTour.build(adjacency, 0);
        assertArrayEquals(new int[] {0, 1, 3, 4, 2, 5}, tour.order());
        assertArrayEquals(new int[] {0, 1, 4, 2, 3, 5}, tour.tin());
        assertArrayEquals(new int[] {5, 3, 5, 2, 3, 5}, tour.tout());
        assertTrue(tour.isAncestor(1, 4));
        assertFalse(tour.isAncestor(1, 5));
        assertArrayEquals(new long[] {21, 11, 9, 4, 5, 6}, tour.subtreeSums(new long[] {1, 2, 3, 4, 5, 6}));
        assertEquals(List.of(0, 1, 3, 1, 4, 1, 0, 2, 5, 2, 0), EulerTour.walk(adjacency, 0));
        Random random = new Random(431);
        for (int iteration = 0; iteration < 150; iteration++) {
            int n = 1 + random.nextInt(40);
            var adj = TreeTraversal.adjacencyFromEdges(n, TreeTestSupport.randomTreeEdges(n, random));
            int root = random.nextInt(n);
            EulerTour t = EulerTour.build(adj, root);
            int[][] d = TreeTestSupport.allPairsDistances(adj);
            long[] value = new long[n];
            for (int i = 0; i < n; i++) value[i] = random.nextInt(1000);
            long[] sums = t.subtreeSums(value);
            for (int u = 0; u < n; u++) {
                long expected = 0;
                for (int v = 0; v < n; v++) {
                    boolean ancestor = d[root][v] == d[root][u] + d[u][v];
                    assertEquals(ancestor, t.isAncestor(u, v));
                    if (ancestor) expected += value[v];
                }
                assertEquals(expected, sums[u]);
            }
            List<Integer> walk = EulerTour.walk(adj, root);
            assertEquals(2 * n - 1, walk.size());
            for (int i = 1; i < walk.size(); i++) assertEquals(1, d[walk.get(i - 1)][walk.get(i)]);
        }
    }
}
