package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.trees.TreeTraversal;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class MoOnTreesTest {

    @Test
    void entryExitOrderListsEveryVertexTwice() {
        MoOnTrees.EntryExitOrder order = MoOnTrees.entryExit(TreeTraversal.adjacencyFromEdges(4, new int[][] {{0, 1}, {1, 2}, {0, 3}}), 0);
        assertArrayEquals(new int[] {0, 1, 2, 2, 1, 3, 3, 0}, order.flat());
        assertArrayEquals(new int[] {0, 1, 2, 5}, order.in());
        assertArrayEquals(new int[] {7, 4, 3, 6}, order.out());
    }

    @Test
    void pathDistinctMatchesBruteForce() {
        Random random = new Random(803);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(50);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            int[] colours = new int[n];
            for (int i = 0; i < n; i++) colours[i] = random.nextInt(8) * 100;
            TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
            int[][] queries = new int[60][];
            for (int q = 0; q < queries.length; q++) queries[q] = new int[] {random.nextInt(n), random.nextInt(n)};
            int[] got = MoOnTrees.pathDistinct(adjacency, colours, queries);
            for (int q = 0; q < queries.length; q++) {
                Set<Integer> seen = new HashSet<>();
                for (int x : TreeFixtures.path(tree, queries[q][0], queries[q][1])) seen.add(colours[x]);
                assertEquals(seen.size(), got[q]);
            }
        }
    }
}
