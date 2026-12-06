package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ParallelBinarySearchTest {

    @Test
    void matchesSimulation() {
        assertArrayEquals(new int[] {2, 3, -1},
                ParallelBinarySearch.earliestCompletion(4, new int[] {0, 1, 0, 1}, new long[][] {{0, 1, 2}, {2, 3, 1}, {0, 3, 5}}, new long[] {3, 9, 100}));
        Random random = new Random(14201);
        for (int iteration = 0; iteration < 300; iteration++) {
            int m = 1 + random.nextInt(12);
            int q = 1 + random.nextInt(5);
            int[] owner = new int[m];
            for (int p = 0; p < m; p++) owner[p] = random.nextInt(q);
            long[][] updates = new long[random.nextInt(15)][];
            for (int t = 0; t < updates.length; t++) {
                int l = random.nextInt(m);
                updates[t] = new long[] {l, l + random.nextInt(m - l), random.nextInt(5)};
            }
            long[] need = new long[q];
            for (int i = 0; i < q; i++) need[i] = 1 + random.nextInt(25);
            int[] expected = new int[q];
            Arrays.fill(expected, -1);
            long[] value = new long[m];
            for (int t = 0; t < updates.length; t++) {
                for (int p = (int) updates[t][0]; p <= updates[t][1]; p++) value[p] += updates[t][2];
                for (int i = 0; i < q; i++) {
                    if (expected[i] >= 0) continue;
                    long total = 0;
                    for (int p = 0; p < m; p++) {
                        if (owner[p] == i) total += value[p];
                    }
                    if (total >= need[i]) expected[i] = t + 1;
                }
            }
            assertArrayEquals(expected, ParallelBinarySearch.earliestCompletion(m, owner, updates, need));
        }
    }
}
