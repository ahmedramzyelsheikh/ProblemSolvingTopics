package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;

import org.junit.jupiter.api.Test;

class TotientTest {

    @Test
    void eulersTotient() {
        assertEquals(1, Totient.phi(1));
        assertEquals(12, Totient.phi(36));
        assertEquals(1_000_000_006L, Totient.phi(1_000_000_007L));
        int[] table = Totient.phiUpTo(1500);
        for (int n = 1; n <= 1500; n++) {
            int coprime = 0;
            long sum = 0;
            for (int k = 1; k <= n; k++) {
                long g = Gcd.of(k, n);
                if (g == 1) coprime++;
                sum += g;
            }
            assertEquals(coprime, Totient.phi(n));
            assertEquals(coprime, table[n]);
            assertEquals(sum, Totient.gcdSum(n));
        }
        for (long a = 1; a < 50; a++) {
            for (long n = 2; n < 50; n++) {
                if (Gcd.of(a, n) == 1) assertEquals(1, ModularArithmetic.modPow(a, Totient.phi(n), n));
            }
        }
    }
}
