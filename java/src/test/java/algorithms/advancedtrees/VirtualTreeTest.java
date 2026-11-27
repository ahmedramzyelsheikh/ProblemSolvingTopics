package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.trees.TreeTraversal;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class VirtualTreeTest {

    private static int bruteLca(TreeTraversal.RootedTree tree, int u, int v) {
        while (u != v) {
            if (tree.depth()[u] >= tree.depth()[v]) u = tree.parent()[u];
            else v = tree.parent()[v];
        }
        return u;
    }

    @Test
    void keepsKeysAndPairwiseLcas() {
        List<List<Integer>> small = TreeTraversal.adjacencyFromEdges(8, new int[][] {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {4, 5}, {2, 6}, {6, 7}});
        VirtualTreeBuilder builder = new VirtualTreeBuilder(small, 0);
        VirtualTreeBuilder.VirtualTree tree = builder.build(new int[] {3, 5, 7});
        assertArrayEquals(new int[] {0, 1, 3, 5, 7}, tree.vertices());
        assertArrayEquals(new int[] {-1, 0, 1, 1, 0}, tree.parent());
        assertEquals(7, builder.steinerEdges(new int[] {3, 5, 7}));
        Random random = new Random(813);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            int root = random.nextInt(n);
            TreeTraversal.RootedTree rooted = TreeTraversal.rootTree(adjacency, root);
            VirtualTreeBuilder vt = new VirtualTreeBuilder(adjacency, root);
            for (int q = 0; q < 20; q++) {
                int[] keys = new int[1 + random.nextInt(Math.min(n, 8))];
                for (int i = 0; i < keys.length; i++) keys[i] = random.nextInt(n);
                Set<Integer> expected = new HashSet<>();
                for (int a : keys) for (int b : keys) expected.add(bruteLca(rooted, a, b));
                VirtualTreeBuilder.VirtualTree got = vt.build(keys);
                assertEquals(expected.size(), got.vertices().length);
                for (int v : got.vertices()) assertEquals(true, expected.contains(v));
                for (int i = 0; i < got.vertices().length; i++) {
                    int a = rooted.parent()[got.vertices()[i]];
                    while (a >= 0 && !expected.contains(a)) a = rooted.parent()[a];
                    assertEquals(a, got.parent()[i] < 0 ? -1 : got.vertices()[got.parent()[i]]);
                }
                int top = keys[0];
                for (int a : keys) top = bruteLca(rooted, top, a);
                Set<Integer> covered = new HashSet<>();
                for (int a : keys) for (int x = a; x != top; x = rooted.parent()[x]) covered.add(x);
                assertEquals(covered.size(), vt.steinerEdges(keys));
            }
        }
    }
}
