package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BitmaskDpTest {

    private static boolean nextPermutation(int[] p) {
        int i = p.length - 2;
        while (i >= 0 && p[i] >= p[i + 1]) i--;
        if (i < 0) return false;
        int j = p.length - 1;
        while (p[j] <= p[i]) j--;
        int t = p[i];
        p[i] = p[j];
        p[j] = t;
        for (int a = i + 1, b = p.length - 1; a < b; a++, b--) {
            t = p[a];
            p[a] = p[b];
            p[b] = t;
        }
        return true;
    }

    @Test
    void matchesPermutationSearch() {
        assertEquals(80, BitmaskDp.tspMinCycle(new long[][] {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}}));
        assertEquals(1, BitmaskDp.countHamiltonianPaths(List.of(List.of(1, 2), List.of(3), List.of(1, 3), List.of()), 1_000_000_007));
        assertEquals(2, BitmaskDp.minRides(new int[] {2, 3, 3, 5, 6}, 10));
        assertEquals(9, BitmaskDp.minAssignment(new long[][] {{9, 2, 7}, {6, 4, 3}, {5, 8, 1}}));
        Random random = new Random(1001);
        for (int iteration = 0; iteration < 150; iteration++) {
            int n = 1 + random.nextInt(7);
            long[][] dist = new long[n][n];
            long[][] cost = new long[n][n];
            List<List<Integer>> out = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                out.add(new ArrayList<>());
                for (int j = 0; j < n; j++) {
                    dist[i][j] = i == j ? 0 : random.nextInt(5) == 0 ? -1 : random.nextInt(20);
                    cost[i][j] = random.nextInt(30);
                    if (i != j && random.nextBoolean()) out.get(i).add(j);
                }
            }
            int capacity = 5 + random.nextInt(10);
            int[] weights = new int[n];
            for (int i = 0; i < n; i++) weights[i] = 1 + random.nextInt(capacity);
            long bestCycle = Long.MAX_VALUE;
            long paths = 0;
            long assignment = Long.MAX_VALUE;
            int rides = Integer.MAX_VALUE;
            int[] perm = new int[n];
            for (int i = 0; i < n; i++) perm[i] = i;
            do {
                long total = 0;
                for (int i = 0; i < n; i++) total += cost[i][perm[i]];
                assignment = Math.min(assignment, total);
                int count = 1;
                int load = 0;
                for (int p : perm) {
                    if (load + weights[p] > capacity) {
                        count++;
                        load = 0;
                    }
                    load += weights[p];
                }
                rides = Math.min(rides, count);
                if (perm[0] != 0) continue;
                boolean ok = true;
                long length = 0;
                for (int i = 0; i < n && ok; i++) {
                    long d = dist[perm[i]][perm[(i + 1) % n]];
                    if (d < 0) ok = false;
                    else length += d;
                }
                if (ok) bestCycle = Math.min(bestCycle, n == 1 ? 0 : length);
                if (perm[n - 1] == n - 1) {
                    boolean path = true;
                    for (int i = 0; i + 1 < n && path; i++) path = out.get(perm[i]).contains(perm[i + 1]);
                    if (path) paths++;
                }
            } while (nextPermutation(perm));
            assertEquals(bestCycle == Long.MAX_VALUE ? -1 : bestCycle, BitmaskDp.tspMinCycle(dist));
            assertEquals(paths, BitmaskDp.countHamiltonianPaths(out, 1_000_000_007));
            assertEquals(assignment, BitmaskDp.minAssignment(cost));
            assertEquals(rides, BitmaskDp.minRides(weights, capacity));
        }
    }
}
