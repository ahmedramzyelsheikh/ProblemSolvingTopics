package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import algorithms.trees.TreeTraversal;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class LcaTest {

    @Test
    void liftingAndEulerMatchBruteForce() {
        List<List<Integer>> small = TreeTraversal.adjacencyFromEdges(7, new int[][] {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {4, 5}, {2, 6}});
        BinaryLifting lifting = new BinaryLifting(small, 0);
        assertEquals(1, lifting.lca(3, 5));
        assertEquals(0, lifting.lca(5, 6));
        assertEquals(1, lifting.kthAncestor(5, 2));
        assertEquals(-1, lifting.kthAncestor(5, 4));
        assertEquals(4, lifting.distance(3, 6));
        assertEquals(2, lifting.kthOnPath(3, 6, 3));
        Random random = new Random(801);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(70);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            int root = random.nextInt(n);
            TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
            BinaryLifting bl = new BinaryLifting(adjacency, root);
            EulerLca euler = new EulerLca(adjacency, root);
            for (int q = 0; q < 60; q++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                List<Integer> path = TreeFixtures.path(tree, u, v);
                int w = TreeFixtures.highest(tree, path);
                assertEquals(w, bl.lca(u, v));
                assertEquals(w, euler.lca(u, v));
                assertEquals(path.size() - 1, bl.distance(u, v));
                int k = random.nextInt(path.size() + 1);
                assertEquals(k < path.size() ? path.get(k) : -1, bl.kthOnPath(u, v, k));
                int steps = random.nextInt(n + 1);
                int a = u;
                for (int s = 0; s < steps && a >= 0; s++) a = tree.parent()[a];
                assertEquals(a, bl.kthAncestor(u, steps));
            }
        }
    }

    @Test
    void successorLiftingJumps() {
        Random random = new Random(802);
        for (int iteration = 0; iteration < 50; iteration++) {
            int n = 1 + random.nextInt(40);
            int[] next = new int[n];
            for (int i = 0; i < n; i++) next[i] = random.nextInt(n);
            SuccessorLifting lifting = new SuccessorLifting(next, 1000);
            for (int q = 0; q < 40; q++) {
                int start = random.nextInt(n);
                int steps = random.nextInt(1001);
                int v = start;
                for (int s = 0; s < steps; s++) v = next[v];
                assertEquals(v, lifting.jump(start, steps));
            }
        }
        SuccessorLifting big = new SuccessorLifting(new int[] {1, 2, 0}, 1_000_000_000_000_000_000L);
        assertEquals(1, big.jump(0, 1_000_000_000_000_000_000L));
        assertThrows(IndexOutOfBoundsException.class, () -> big.jump(0, -1));
    }
}
