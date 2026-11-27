package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.trees.TreeTraversal;
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class RerootingTest {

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
    void sumsOfDistancesAndEccentricities() {
        List<List<Integer>> star = TreeTraversal.adjacencyFromEdges(6, new int[][] {{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}});
        assertArrayEquals(new long[] {8, 12, 6, 10, 10, 10}, Rerooting.sumOfDistances(star));
        assertArrayEquals(new int[] {2, 3, 2, 3, 3, 3}, Rerooting.farthestDistances(star));
        Random random = new Random(804);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            long[] sums = Rerooting.sumOfDistances(adjacency);
            int[] far = Rerooting.farthestDistances(adjacency);
            for (int v = 0; v < n; v++) {
                int[] dist = distancesFrom(adjacency, v);
                assertEquals(Arrays.stream(dist).asLongStream().sum(), sums[v]);
                assertEquals(Arrays.stream(dist).max().orElseThrow(), far[v]);
            }
        }
    }

    @Test
    void customCombinationCountsVertices() {
        Random random = new Random(805);
        for (int iteration = 0; iteration < 50; iteration++) {
            int n = 1 + random.nextInt(40);
            List<Long> sizes = Rerooting.reroot(TreeFixtures.randomTree(n, random), 0L, Long::sum, (s, c, p) -> s, (acc, v) -> acc + 1);
            for (long s : sizes) assertEquals(n, s);
        }
    }
}
