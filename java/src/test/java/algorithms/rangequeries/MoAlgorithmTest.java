package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class MoAlgorithmTest {

    private static int distinct(int[] a, int l, int r) {
        Set<Integer> seen = new HashSet<>();
        for (int i = l; i < r; i++) seen.add(a[i]);
        return seen.size();
    }

    @Test
    void distinctQueriesMatchBruteForce() {
        assertArrayEquals(new int[] {3, 2, 0}, MoAlgorithm.distinctInRanges(new int[] {1, 2, 1, 3}, new int[][] {{0, 4}, {1, 3}, {2, 2}}));
        Random random = new Random(721);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(50);
            int[] a = new int[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(10) * 1000 - 3000;
            int q = 1 + random.nextInt(60);
            int[][] queries = new int[q][];
            for (int i = 0; i < q; i++) {
                int l = random.nextInt(n + 1);
                queries[i] = new int[] {l, l + random.nextInt(n - l + 1)};
            }
            int[] answer = MoAlgorithm.distinctInRanges(a, queries);
            for (int i = 0; i < q; i++) assertEquals(distinct(a, queries[i][0], queries[i][1]), answer[i]);
        }
    }

    @Test
    void updatesAreAppliedInTimeOrder() {
        Random random = new Random(722);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(40);
            int[] a = new int[n];
            for (int i = 0; i < n; i++) a[i] = random.nextInt(8);
            int[] current = a.clone();
            List<MoAlgorithm.Operation> ops = new ArrayList<>();
            List<Integer> expected = new ArrayList<>();
            for (int step = 0; step < 80; step++) {
                if (random.nextBoolean()) {
                    int p = random.nextInt(n);
                    int v = random.nextInt(12);
                    ops.add(new MoAlgorithm.Operation(true, p, v));
                    current[p] = v;
                } else {
                    int l = random.nextInt(n + 1);
                    int r = l + random.nextInt(n - l + 1);
                    ops.add(new MoAlgorithm.Operation(false, l, r));
                    expected.add(distinct(current, l, r));
                }
            }
            assertEquals(expected, MoAlgorithm.distinctWithUpdates(a, ops));
        }
    }
}
