package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.trees.TreeTraversal;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class TreeDpTest {

    @Test
    void treeResultsMatchSubsetSearch() {
        List<List<Integer>> path = TreeTraversal.adjacencyFromEdges(5, new int[][] {{0, 1}, {1, 2}, {2, 3}, {3, 4}});
        assertEquals(3, TreeDp.maxWeightIndependentSet(path, new long[] {1, 1, 1, 1, 1}));
        assertEquals(2, TreeDp.maxMatching(path));
        assertEquals(2, TreeDp.minVertexCover(path));
        assertEquals(13, TreeDp.countIndependentSets(path, 1_000_000_007));
        Random random = new Random(1004);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(12);
            List<Integer> label = new ArrayList<>();
            for (int i = 0; i < n; i++) label.add(i);
            Collections.shuffle(label, random);
            int[][] edges = new int[n - 1][];
            for (int v = 1; v < n; v++) edges[v - 1] = new int[] {label.get(v), label.get(random.nextInt(v))};
            List<List<Integer>> adjacency = TreeTraversal.adjacencyFromEdges(n, edges);
            long[] weight = new long[n];
            for (int i = 0; i < n; i++) weight[i] = random.nextInt(20);
            long bestSet = 0;
            long sets = 0;
            int cover = n;
            for (int mask = 0; mask < 1 << n; mask++) {
                boolean independent = true;
                boolean covers = true;
                for (int[] e : edges) {
                    if ((mask >> e[0] & 1) == 1 && (mask >> e[1] & 1) == 1) independent = false;
                    if ((mask >> e[0] & 1) == 0 && (mask >> e[1] & 1) == 0) covers = false;
                }
                if (independent) {
                    sets++;
                    long total = 0;
                    for (int v = 0; v < n; v++) if ((mask >> v & 1) == 1) total += weight[v];
                    bestSet = Math.max(bestSet, total);
                }
                if (covers) cover = Math.min(cover, Integer.bitCount(mask));
            }
            int matching = 0;
            for (int mask = 0; mask < 1 << edges.length; mask++) {
                boolean[] used = new boolean[n];
                boolean ok = true;
                for (int e = 0; e < edges.length && ok; e++) {
                    if ((mask >> e & 1) == 0) continue;
                    if (used[edges[e][0]] || used[edges[e][1]]) ok = false;
                    used[edges[e][0]] = true;
                    used[edges[e][1]] = true;
                }
                if (ok) matching = Math.max(matching, Integer.bitCount(mask));
            }
            assertEquals(bestSet, TreeDp.maxWeightIndependentSet(adjacency, weight));
            assertEquals(sets, TreeDp.countIndependentSets(adjacency, 1_000_000_007));
            assertEquals(cover, TreeDp.minVertexCover(adjacency));
            assertEquals(matching, TreeDp.maxMatching(adjacency));
        }
    }
}
