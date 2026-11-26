package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import algorithms.trees.TreeDiameter.Edge;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class TreeDiameterTest {

    @Test
    void smallTrees() {
        var adjacency = TreeTraversal.adjacencyFromEdges(7, new int[][] {{0, 1}, {1, 2}, {2, 3}, {1, 4}, {4, 5}, {5, 6}});
        var diameter = TreeDiameter.find(TreeDiameter.unitWeights(adjacency));
        assertEquals(5, diameter.length());
        assertEquals(6, diameter.path().size());
        assertEquals(List.of(1, 4), TreeDiameter.centers(adjacency));
        assertEquals(List.of(0), TreeDiameter.centers(TreeTraversal.adjacencyFromEdges(1, new int[0][])));
        assertEquals(List.of(0, 1), TreeDiameter.centers(TreeTraversal.adjacencyFromEdges(2, new int[][] {{0, 1}})));
        List<List<Edge>> weighted = new ArrayList<>();
        for (int i = 0; i < 4; i++) weighted.add(new ArrayList<>());
        int[][] edges = {{0, 1, 5}, {1, 2, 1}, {1, 3, 7}};
        for (int[] e : edges) {
            weighted.get(e[0]).add(new Edge(e[1], e[2]));
            weighted.get(e[1]).add(new Edge(e[0], e[2]));
        }
        assertEquals(12, TreeDiameter.find(weighted).length());
        assertArrayEquals(new long[] {12, 7, 8, 12}, TreeDiameter.eccentricities(weighted));
        weighted.get(0).set(0, new Edge(1, -1));
        assertThrows(IllegalArgumentException.class, () -> TreeDiameter.find(weighted));
    }

    @Test
    void matchesAllPairsDistances() {
        Random random = new Random(421);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(40);
            var adjacency = TreeTraversal.adjacencyFromEdges(n, TreeTestSupport.randomTreeEdges(n, random));
            int[][] d = TreeTestSupport.allPairsDistances(adjacency);
            long[] eccentricity = new long[n];
            long best = 0;
            for (int u = 0; u < n; u++) {
                for (int v = 0; v < n; v++) eccentricity[u] = Math.max(eccentricity[u], d[u][v]);
                best = Math.max(best, eccentricity[u]);
            }
            var diameter = TreeDiameter.find(TreeDiameter.unitWeights(adjacency));
            assertEquals(best, diameter.length());
            assertEquals(best + 1, diameter.path().size());
            for (int i = 1; i < diameter.path().size(); i++) assertEquals(1, d[diameter.path().get(i - 1)][diameter.path().get(i)]);
            assertArrayEquals(eccentricity, TreeDiameter.eccentricities(TreeDiameter.unitWeights(adjacency)));
            long radius = Long.MAX_VALUE;
            for (long e : eccentricity) radius = Math.min(radius, e);
            List<Integer> centres = new ArrayList<>();
            for (int v = 0; v < n; v++) if (eccentricity[v] == radius) centres.add(v);
            assertEquals(centres, TreeDiameter.centers(adjacency));
        }
    }
}
