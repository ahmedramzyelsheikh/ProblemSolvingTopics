package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.trees.TreeTraversal;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.TreeMap;
import org.junit.jupiter.api.Test;

class SmallToLargeTest {

    @Test
    void subtreeStatisticsMatchBruteForce() {
        List<List<Integer>> small = TreeTraversal.adjacencyFromEdges(5, new int[][] {{0, 1}, {0, 2}, {2, 3}, {2, 4}});
        int[] colours = {1, 2, 3, 3, 2};
        assertArrayEquals(new int[] {3, 1, 2, 1, 1}, SmallToLarge.subtreeDistinctCounts(small, colours, 0));
        assertArrayEquals(new long[] {5, 2, 3, 3, 2}, SmallToLarge.subtreeModeSums(small, colours, 0));
        Random random = new Random(806);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random, iteration % 4 == 0);
            int[] c = new int[n];
            for (int i = 0; i < n; i++) c[i] = 1 + random.nextInt(6);
            int root = random.nextInt(n);
            TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
            int[] distinct = SmallToLarge.subtreeDistinctCounts(adjacency, c, root);
            long[] modes = SmallToLarge.subtreeModeSums(adjacency, c, root);
            for (int v = 0; v < n; v++) {
                Map<Integer, Integer> count = new TreeMap<>();
                for (int x = 0; x < n; x++) if (TreeFixtures.inSubtree(tree, v, x)) count.merge(c[x], 1, Integer::sum);
                int best = count.values().stream().mapToInt(Integer::intValue).max().orElseThrow();
                long sum = 0;
                for (Map.Entry<Integer, Integer> e : count.entrySet()) if (e.getValue() == best) sum += e.getKey();
                assertEquals(count.size(), distinct[v]);
                assertEquals(sum, modes[v]);
            }
        }
    }
}
