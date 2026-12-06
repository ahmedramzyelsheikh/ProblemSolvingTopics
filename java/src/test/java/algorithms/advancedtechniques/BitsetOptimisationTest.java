package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;

import algorithms.advancedtechniques.BitsetOptimisation.DynamicBitset;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class BitsetOptimisationTest {

    @Test
    void shiftAcrossWordBoundaries() {
        Random random = new Random(14301);
        for (int iteration = 0; iteration < 300; iteration++) {
            int bits = 1 + random.nextInt(300);
            DynamicBitset b = new DynamicBitset(bits);
            boolean[] naive = new boolean[bits];
            for (int k = 0; k < 20; k++) {
                int i = random.nextInt(bits);
                b.set(i);
                naive[i] = true;
            }
            int shift = random.nextInt(200);
            b.orShiftLeft(shift);
            boolean[] expected = naive.clone();
            for (int i = 0; i + shift < bits; i++) {
                if (naive[i]) expected[i + shift] = true;
            }
            int count = 0;
            for (int i = 0; i < bits; i++) {
                assertEquals(expected[i], b.test(i));
                if (expected[i]) count++;
            }
            assertEquals(count, b.count());
        }
    }

    @Test
    void subsetSums() {
        DynamicBitset sums = BitsetOptimisation.subsetSums(new int[] {3, 5, 9}, 20);
        Set<Integer> expectedSums = Set.of(0, 3, 5, 8, 9, 12, 14, 17);
        for (int s = 0; s <= 20; s++) assertEquals(expectedSums.contains(s), sums.test(s));
        Random random = new Random(14302);
        for (int iteration = 0; iteration < 200; iteration++) {
            int[] weights = new int[random.nextInt(10)];
            for (int i = 0; i < weights.length; i++) weights[i] = 1 + random.nextInt(40);
            int limit = random.nextInt(300);
            boolean[] dp = new boolean[limit + 1];
            dp[0] = true;
            for (int w : weights) {
                for (int s = limit; s >= w; s--) dp[s] |= dp[s - w];
            }
            DynamicBitset fast = BitsetOptimisation.subsetSums(weights, limit);
            for (int s = 0; s <= limit; s++) assertEquals(dp[s], fast.test(s));
        }
    }

    @Test
    void reachabilityAndTriangles() {
        Random random = new Random(14303);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(80);
            List<int[]> edges = new ArrayList<>();
            Set<Long> unique = new LinkedHashSet<>();
            int m = random.nextInt(200);
            for (int i = 0; i < m; i++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                if (u == v) continue;
                edges.add(new int[] {Math.min(u, v), Math.max(u, v)});
                unique.add((long) Math.min(u, v) * 1000 + Math.max(u, v));
            }
            int[] counts = BitsetOptimisation.reachableCounts(n, edges.toArray(new int[0][]));
            for (int s = 0; s < n; s++) {
                boolean[] seen = new boolean[n];
                seen[s] = true;
                int reached = 1;
                for (int v = s; v < n; v++) {
                    if (!seen[v]) continue;
                    for (int[] e : edges) {
                        if (e[0] == v && !seen[e[1]]) {
                            seen[e[1]] = true;
                            reached++;
                        }
                    }
                }
                assertEquals(reached, counts[s]);
            }
            int[][] simple = unique.stream().map(key -> new int[] {(int) (key / 1000), (int) (key % 1000)}).toArray(int[][]::new);
            Set<Long> set = new HashSet<>(unique);
            long triangles = 0;
            for (int a = 0; a < n; a++) {
                for (int b = a + 1; b < n; b++) {
                    if (!set.contains((long) a * 1000 + b)) continue;
                    for (int c = b + 1; c < n; c++) {
                        if (set.contains((long) a * 1000 + c) && set.contains((long) b * 1000 + c)) triangles++;
                    }
                }
            }
            assertEquals(triangles, BitsetOptimisation.countTriangles(n, simple));
        }
    }
}
