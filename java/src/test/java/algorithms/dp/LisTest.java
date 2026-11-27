package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class LisTest {

    @Test
    void lengthsIndicesAndCountsMatchBruteForce() {
        long[] a = {3, 1, 4, 1, 5, 9, 2, 6};
        assertEquals(4, Lis.length(a));
        assertEquals(4, Lis.length(a, false));
        assertEquals(3, Lis.length(new long[] {2, 2, 2}, false));
        assertEquals(0, Lis.length(new long[0]));
        Random random = new Random(903);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = random.nextInt(13);
            long[] v = new long[n];
            for (int i = 0; i < n; i++) v[i] = random.nextInt(8);
            int strict = 0;
            int loose = 0;
            long count = 0;
            for (int mask = 1; mask < 1 << n; mask++) {
                long last = -1;
                boolean inc = true;
                boolean nondec = true;
                boolean first = true;
                for (int i = 0; i < n; i++) {
                    if ((mask >> i & 1) == 0) continue;
                    if (!first) {
                        if (v[i] <= last) inc = false;
                        if (v[i] < last) nondec = false;
                    }
                    first = false;
                    last = v[i];
                }
                int bits = Integer.bitCount(mask);
                if (nondec) loose = Math.max(loose, bits);
                if (!inc) continue;
                if (bits > strict) {
                    strict = bits;
                    count = 0;
                }
                if (bits == strict) count++;
            }
            assertEquals(strict, Lis.length(v));
            assertEquals(loose, Lis.length(v, false));
            List<Integer> indices = Lis.indices(v);
            assertEquals(strict, indices.size());
            for (int i = 1; i < indices.size(); i++) {
                assertTrue(indices.get(i - 1) < indices.get(i));
                assertTrue(v[indices.get(i - 1)] < v[indices.get(i)]);
            }
            assertEquals(new Lis.Count(strict, n == 0 ? 0 : count), Lis.count(v, 1_000_000_007));
        }
    }
}
