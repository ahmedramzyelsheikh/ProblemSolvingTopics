package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class MobiusTest {

    @Test
    void mobiusFunction() {
        int[] mu = Mobius.upTo(10000);
        assertEquals(1, mu[1]);
        assertEquals(0, mu[4]);
        assertEquals(-1, mu[30]);
        for (int n = 1; n <= 10000; n++) {
            assertEquals(Mobius.of(n), mu[n]);
            long divisorSum = 0;
            for (long d : Factorization.divisors(n)) divisorSum += mu[(int) d];
            assertEquals(n == 1 ? 1 : 0, divisorSum);
        }
    }

    @Test
    void countCoprimePairsInAnArray() {
        assertEquals(19, Mobius.countCoprimePairs(new int[] {5, 4, 20, 1, 16, 17, 5, 15}));
        assertEquals(0, Mobius.countCoprimePairs(new int[0]));
        Random random = new Random(151);
        for (int iteration = 0; iteration < 200; iteration++) {
            int[] values = new int[random.nextInt(30)];
            for (int i = 0; i < values.length; i++) values[i] = 1 + random.nextInt(60);
            long expected = 0;
            for (int i = 0; i < values.length; i++)
                for (int j = i + 1; j < values.length; j++) if (Gcd.of(values[i], values[j]) == 1) expected++;
            assertEquals(expected, Mobius.countCoprimePairs(values));
        }
    }

    @Test
    void orderedCoprimePairsUpToN() {
        for (int n = 1; n <= 120; n++) {
            long expected = 0;
            for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (Gcd.of(i, j) == 1) expected++;
            assertEquals(expected, Mobius.countCoprimeOrderedPairsUpTo(n));
        }
        int[] phi = Totient.phiUpTo(1_000_000);
        long phiSum = 0;
        for (int k = 1; k <= 1_000_000; k++) phiSum += phi[k];
        assertEquals(2 * phiSum - 1, Mobius.countCoprimeOrderedPairsUpTo(1_000_000));
    }
}
