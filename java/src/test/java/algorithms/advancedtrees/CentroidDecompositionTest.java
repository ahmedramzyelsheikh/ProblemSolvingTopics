package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.trees.TreeTraversal;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class CentroidDecompositionTest {

    private static int[] distancesFrom(List<List<Integer>> adjacency, int source) {
        int[] dist = new int[adjacency.size()];
        Arrays.fill(dist, -1);
        Deque<Integer> pending = new ArrayDeque<>();
        dist[source] = 0;
        pending.add(source);
        while (!pending.isEmpty()) {
            int u = pending.poll();
            for (int v : adjacency.get(u)) {
                if (dist[v] >= 0) continue;
                dist[v] = dist[u] + 1;
                pending.add(v);
            }
        }
        return dist;
    }

    @Test
    void decompositionIsBalancedWithTrueDistances() {
        Random random = new Random(811);
        for (int iteration = 0; iteration < 80; iteration++) {
            int n = 1 + random.nextInt(80);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random, iteration % 3 == 0);
            CentroidDecomposition cd = new CentroidDecomposition(adjacency);
            int[] component = new int[n];
            for (int v = 0; v < n; v++) {
                List<CentroidDecomposition.Ancestor> list = cd.ancestors(v);
                assertEquals(new CentroidDecomposition.Ancestor(v, 0), list.get(list.size() - 1));
                assertEquals(cd.level(v) + 1, list.size());
                assertTrue(1 << (list.size() - 1) <= n);
                int[] dist = distancesFrom(adjacency, v);
                for (int i = 0; i < list.size(); i++) {
                    assertEquals(dist[list.get(i).centroid()], list.get(i).distance());
                    component[list.get(i).centroid()]++;
                    if (i > 0) assertEquals(list.get(i - 1).centroid(), cd.parent(list.get(i).centroid()));
                }
            }
            for (int c = 0; c < n; c++) {
                if (cd.parent(c) >= 0) assertTrue(2 * component[c] <= component[cd.parent(c)]);
            }
            assertEquals(n, component[cd.root()]);
        }
    }

    @Test
    void fixedLengthPathsAndNearestMarked() {
        assertEquals(3, CentroidDecomposition.countPathsOfLength(TreeTraversal.adjacencyFromEdges(5, new int[][] {{0, 1}, {1, 2}, {2, 3}, {3, 4}}), 2));
        Random random = new Random(812);
        for (int iteration = 0; iteration < 80; iteration++) {
            int n = 1 + random.nextInt(60);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            int[][] dist = new int[n][];
            for (int v = 0; v < n; v++) dist[v] = distancesFrom(adjacency, v);
            for (int length = 1; length <= 6; length++) {
                long expected = 0;
                for (int u = 0; u < n; u++) {
                    for (int v = u + 1; v < n; v++) if (dist[u][v] == length) expected++;
                }
                assertEquals(expected, CentroidDecomposition.countPathsOfLength(adjacency, length));
            }
            NearestMarked nearest = new NearestMarked(adjacency);
            List<Integer> marked = new ArrayList<>();
            for (int step = 0; step < 60; step++) {
                int v = random.nextInt(n);
                if (random.nextBoolean()) {
                    nearest.mark(v);
                    marked.add(v);
                }
                int best = -1;
                for (int m : marked) if (best < 0 || dist[v][m] < best) best = dist[v][m];
                assertEquals(best, nearest.nearest(v));
            }
        }
    }
}
