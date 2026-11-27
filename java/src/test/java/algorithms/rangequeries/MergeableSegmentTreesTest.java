package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MergeableSegmentTreesTest {

    @Test
    void mergeAddsCountsAndKeepsTheMode() {
        MergeableSegmentTrees forest = new MergeableSegmentTrees(16);
        int a = forest.make(3);
        a = forest.insert(a, 5, 2);
        int b = forest.make(3);
        b = forest.insert(b, 7);
        int merged = forest.merge(a, b);
        assertEquals(5L, forest.total(merged));
        assertEquals(new MergeableSegmentTrees.Mode(3, 2), forest.mode(merged));
        assertEquals(3L, forest.count(merged, 4, 8));
    }

    @Test
    void subtreeModesMatchBruteForce() {
        Random random = new Random(726);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(40);
            List<List<Integer>> adjacency = new ArrayList<>();
            for (int i = 0; i < n; i++) adjacency.add(new ArrayList<>());
            int[] parent = new int[n];
            parent[0] = -1;
            for (int v = 1; v < n; v++) {
                parent[v] = random.nextInt(v);
                adjacency.get(v).add(parent[v]);
                adjacency.get(parent[v]).add(v);
            }
            int[] colours = new int[n];
            for (int i = 0; i < n; i++) colours[i] = random.nextInt(6);
            MergeableSegmentTrees.Mode[] modes = MergeableSegmentTrees.subtreeModes(adjacency, colours, 0);
            for (int v = 0; v < n; v++) {
                long[] count = new long[6];
                for (int u = 0; u < n; u++) {
                    int w = u;
                    while (w != -1 && w != v) w = parent[w];
                    if (w == v) count[colours[u]]++;
                }
                int best = 0;
                for (int c = 1; c < 6; c++) if (count[c] > count[best]) best = c;
                assertEquals(new MergeableSegmentTrees.Mode(best, count[best]), modes[v]);
            }
        }
    }
}
