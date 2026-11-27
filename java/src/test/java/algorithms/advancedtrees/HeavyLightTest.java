package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.trees.TreeTraversal;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class HeavyLightTest {

    @Test
    void segmentsCoverExactlyThePath() {
        Random random = new Random(807);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(80);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            int root = random.nextInt(n);
            TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
            HeavyLight hld = new HeavyLight(adjacency, root);
            for (int v = 0; v < n; v++) {
                assertEquals(v, hld.vertexAt(hld.position(v)));
                int[] range = hld.subtreeRange(v);
                for (int i = range[0]; i < range[1]; i++) assertTrue(TreeFixtures.inSubtree(tree, v, hld.vertexAt(i)));
            }
            int bound = 2 * (32 - Integer.numberOfLeadingZeros(n));
            for (int q = 0; q < 50; q++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                List<Integer> path = TreeFixtures.path(tree, u, v);
                int w = TreeFixtures.highest(tree, path);
                assertEquals(w, hld.lca(u, v));
                for (boolean edges : new boolean[] {false, true}) {
                    List<int[]> segments = hld.pathSegments(u, v, edges);
                    assertTrue(segments.size() <= bound);
                    List<Integer> covered = new ArrayList<>();
                    for (int[] s : segments) for (int i = s[0]; i < s[1]; i++) covered.add(hld.vertexAt(i));
                    List<Integer> want = new ArrayList<>(path);
                    if (edges) want.remove(Integer.valueOf(w));
                    Collections.sort(covered);
                    Collections.sort(want);
                    assertEquals(want, covered);
                }
            }
        }
    }

    @Test
    void pathAndSubtreeQueriesWithUpdates() {
        Random random = new Random(808);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            List<List<Integer>> adjacency = TreeFixtures.randomTree(n, random);
            TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, 0);
            long[] value = new long[n];
            for (int i = 0; i < n; i++) value[i] = random.nextInt(41) - 20;
            PathQueries queries = new PathQueries(adjacency, value, 0);
            for (int step = 0; step < 80; step++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                if (random.nextInt(3) == 0) {
                    value[u] = random.nextInt(41) - 20;
                    queries.set(u, value[u]);
                }
                long sum = 0;
                long best = Long.MIN_VALUE;
                for (int x : TreeFixtures.path(tree, u, v)) {
                    sum += value[x];
                    best = Math.max(best, value[x]);
                }
                assertEquals(sum, queries.pathSum(u, v));
                assertEquals(best, queries.pathMax(u, v));
                long sub = 0;
                for (int x = 0; x < n; x++) if (TreeFixtures.inSubtree(tree, u, x)) sub += value[x];
                assertEquals(sub, queries.subtreeSum(u));
            }
        }
    }
}
