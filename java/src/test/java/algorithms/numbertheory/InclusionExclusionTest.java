package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class InclusionExclusionTest {

    @Test
    void countDivisibleByAny() {
        assertEquals(12, InclusionExclusion.countDivisibleByAny(20, new long[] {2, 5}));
        assertEquals(0, InclusionExclusion.countDivisibleByAny(20, new long[0]));
        Random random = new Random(141);
        for (int iteration = 0; iteration < 300; iteration++) {
            long n = random.nextInt(500);
            long[] ds = new long[random.nextInt(6)];
            for (int i = 0; i < ds.length; i++) ds[i] = 1 + random.nextInt(30);
            long expected = 0;
            for (long x = 1; x <= n; x++) {
                for (long d : ds) {
                    if (x % d == 0) {
                        expected++;
                        break;
                    }
                }
            }
            assertEquals(expected, InclusionExclusion.countDivisibleByAny(n, ds));
        }
    }

    @Test
    void countCoprimeUpTo() {
        assertEquals(12, InclusionExclusion.countCoprimeUpTo(36, 36));
        assertEquals(0, InclusionExclusion.countCoprimeUpTo(0, 5));
        for (long x = 1; x <= 80; x++) {
            for (long n = 0; n <= 120; n += 7) {
                long expected = 0;
                for (long k = 1; k <= n; k++) if (Gcd.of(k, x) == 1) expected++;
                assertEquals(expected, InclusionExclusion.countCoprimeUpTo(n, x));
            }
        }
    }

    @Test
    void derangements() {
        long[] known = {1, 0, 1, 2, 9, 44, 265, 1854, 14833, 133496};
        for (int n = 0; n < known.length; n++) assertEquals(known[n], InclusionExclusion.derangements(n));
        for (int n = 2; n <= 20; n++) {
            assertEquals((n - 1) * (InclusionExclusion.derangements(n - 1) + InclusionExclusion.derangements(n - 2)),
                    InclusionExclusion.derangements(n));
        }
    }
}
