package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class OfflineQueriesTest {

    @Test
    void distinctValuesInRanges() {
        assertArrayEquals(new int[] {3, 2, 1, 2}, OfflineQueries.distinctInRanges(new int[] {1, 2, 1, 3, 2}, new int[][] {{0, 4}, {1, 2}, {2, 2}, {0, 2}}));
        Random random = new Random(14001);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(40);
            int[] a = new int[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(8);
            int[][] queries = new int[random.nextInt(30)][];
            for (int q = 0; q < queries.length; q++) {
                int l = random.nextInt(n);
                queries[q] = new int[] {l, l + random.nextInt(n - l)};
            }
            int[] answer = OfflineQueries.distinctInRanges(a, queries);
            for (int q = 0; q < queries.length; q++) {
                assertEquals(Arrays.stream(a, queries[q][0], queries[q][1] + 1).distinct().count(), answer[q]);
            }
        }
    }

    @Test
    void connectivityUnderAWeightLimit() {
        Random random = new Random(14002);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(10);
            long[][] edges = new long[random.nextInt(20)][];
            for (int i = 0; i < edges.length; i++) edges[i] = new long[] {random.nextInt(n), random.nextInt(n), random.nextInt(10)};
            long[][] queries = new long[random.nextInt(20)][];
            for (int i = 0; i < queries.length; i++) queries[i] = new long[] {random.nextInt(n), random.nextInt(n), random.nextInt(12) - 1};
            boolean[] answer = OfflineQueries.thresholdConnectivity(n, edges, queries);
            for (int q = 0; q < queries.length; q++) {
                boolean[] seen = new boolean[n];
                int s = (int) queries[q][0];
                seen[s] = true;
                ArrayDeque<Integer> bfs = new ArrayDeque<>();
                bfs.add(s);
                while (!bfs.isEmpty()) {
                    int x = bfs.poll();
                    for (long[] e : edges) {
                        if (e[2] > queries[q][2]) continue;
                        int y = e[0] == x ? (int) e[1] : e[1] == x ? (int) e[0] : -1;
                        if (y < 0 || seen[y]) continue;
                        seen[y] = true;
                        bfs.add(y);
                    }
                }
                assertEquals(seen[(int) queries[q][1]], answer[q]);
            }
        }
    }
}
