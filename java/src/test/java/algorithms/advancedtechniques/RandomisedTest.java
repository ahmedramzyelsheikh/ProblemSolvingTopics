package algorithms.advancedtechniques;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.advancedtechniques.Randomised.RangeMultisetHash;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import java.util.stream.IntStream;
import org.junit.jupiter.api.Test;

class RandomisedTest {

    @Test
    void quickselectMatchesSorting() {
        Random random = new Random(14401);
        for (int iteration = 0; iteration < 500; iteration++) {
            long[] a = new long[1 + random.nextInt(50)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(10);
            long[] sorted = a.clone();
            Arrays.sort(sorted);
            int k = random.nextInt(a.length);
            assertEquals(sorted[k], Randomised.quickselect(a, k, random));
        }
    }

    @Test
    void freivaldsAcceptsTrueAndRejectsWrongProducts() {
        Random random = new Random(14402);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(8);
            long[][] a = new long[n][n];
            long[][] b = new long[n][n];
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    a[i][j] = random.nextInt(100);
                    b[i][j] = random.nextInt(100);
                }
            }
            long[][] c = new long[n][n];
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    for (int t = 0; t < n; t++) c[i][j] += a[i][t] * b[t][j];
                }
            }
            assertTrue(Randomised.freivalds(a, b, c, 20, random));
            c[random.nextInt(n)][random.nextInt(n)] += 1 + random.nextInt(5);
            assertFalse(Randomised.freivalds(a, b, c, 40, random));
        }
    }

    @Test
    void rangeMultisetHashing() {
        Random random = new Random(14403);
        for (int iteration = 0; iteration < 200; iteration++) {
            int[] a = new int[1 + random.nextInt(30)];
            for (int i = 0; i < a.length; i++) a[i] = 1 + random.nextInt(6);
            RangeMultisetHash hash = new RangeMultisetHash(a, random);
            for (int query = 0; query < 50; query++) {
                int l1 = random.nextInt(a.length);
                int len = random.nextInt(a.length - l1 + 1);
                int l2 = random.nextInt(a.length - len + 1);
                int[] x = Arrays.copyOfRange(a, l1, l1 + len);
                int[] y = Arrays.copyOfRange(a, l2, l2 + len);
                Arrays.sort(x);
                Arrays.sort(y);
                assertEquals(Arrays.equals(x, y), hash.sameMultiset(l1, l1 + len, l2, l2 + len));
                assertEquals(Arrays.equals(x, IntStream.rangeClosed(1, len).toArray()), hash.isPermutation(l1, l1 + len));
            }
        }
    }

    @Test
    void shufflesAndSamplesAreUniform() {
        Random random = new Random(14404);
        Map<String, Integer> seen = new HashMap<>();
        for (int trial = 0; trial < 60000; trial++) {
            int[] a = {1, 2, 3};
            Randomised.shuffle(a, random);
            seen.merge(Arrays.toString(a), 1, Integer::sum);
        }
        assertEquals(6, seen.size());
        for (int count : seen.values()) assertTrue(Math.abs(count - 10000) < 600);
        int[] picked = new int[10];
        int[] stream = IntStream.range(0, 10).toArray();
        for (int trial = 0; trial < 50000; trial++) {
            List<Integer> sample = Randomised.reservoirSample(stream, 3, random);
            assertEquals(3, sample.size());
            for (int x : sample) picked[x]++;
        }
        for (int count : picked) assertTrue(Math.abs(count - 15000) < 900);
    }
}
