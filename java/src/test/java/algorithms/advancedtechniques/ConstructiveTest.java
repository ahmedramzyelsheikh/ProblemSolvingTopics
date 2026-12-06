package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.Set;
import java.util.stream.IntStream;
import org.junit.jupiter.api.Test;

class ConstructiveTest {

    private static long inversions(int[] p) {
        long count = 0;
        for (int i = 0; i < p.length; i++) {
            for (int j = i + 1; j < p.length; j++) {
                if (p[i] > p[j]) count++;
            }
        }
        return count;
    }

    private static boolean graphic(int[] degrees) {
        int[] d = Arrays.stream(degrees).boxed().sorted((x, y) -> y - x).mapToInt(Integer::intValue).toArray();
        if (Arrays.stream(d).sum() % 2 != 0) return false;
        long prefix = 0;
        for (int k = 1; k <= d.length; k++) {
            prefix += d[k - 1];
            long right = 0;
            for (int i = k; i < d.length; i++) right += Math.min(d[i], k);
            if (prefix > (long) k * (k - 1) + right) return false;
        }
        return true;
    }

    @Test
    void permutationsWithKInversions() {
        assertArrayEquals(new int[] {4, 2, 1, 3}, Constructive.permutationWithInversions(4, 4));
        for (int n = 1; n <= 8; n++) {
            for (long k = 0; k <= (long) n * (n - 1) / 2; k++) {
                int[] p = Constructive.permutationWithInversions(n, k);
                assertEquals(k, inversions(p));
                int[] sorted = p.clone();
                Arrays.sort(sorted);
                assertArrayEquals(IntStream.rangeClosed(1, n).toArray(), sorted);
            }
        }
    }

    @Test
    void havelHakimiMatchesErdosGallai() {
        assertNull(Constructive.havelHakimi(new int[] {3, 3, 1, 1}));
        Random random = new Random(14601);
        for (int iteration = 0; iteration < 2000; iteration++) {
            int n = 1 + random.nextInt(8);
            int[] d = new int[n];
            for (int i = 0; i < n; i++) d[i] = random.nextInt(n);
            List<int[]> edges = Constructive.havelHakimi(d);
            assertEquals(graphic(d), edges != null);
            if (edges == null) continue;
            int[] degree = new int[n];
            Set<Long> seen = new HashSet<>();
            for (int[] e : edges) {
                assertNotEquals(e[0], e[1]);
                assertTrue(seen.add((long) Math.min(e[0], e[1]) * 100 + Math.max(e[0], e[1])));
                degree[e[0]]++;
                degree[e[1]]++;
            }
            assertArrayEquals(d, degree);
        }
    }

    @Test
    void noEqualNeighbours() {
        Random random = new Random(14602);
        for (int iteration = 0; iteration < 1000; iteration++) {
            int distinct = 1 + random.nextInt(4);
            int[] a = new int[random.nextInt(15)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(distinct);
            Map<Integer, Integer> frequency = new HashMap<>();
            int highest = 0;
            for (int x : a) highest = Math.max(highest, frequency.merge(x, 1, Integer::sum));
            int[] result = Constructive.rearrangeNoAdjacentEqual(a);
            if (highest > (a.length + 1) / 2) {
                assertEquals(0, result.length);
                continue;
            }
            int[] sortedA = a.clone();
            int[] sortedR = result.clone();
            Arrays.sort(sortedA);
            Arrays.sort(sortedR);
            assertArrayEquals(sortedA, sortedR);
            for (int i = 0; i + 1 < result.length; i++) assertNotEquals(result[i], result[i + 1]);
        }
    }
}
