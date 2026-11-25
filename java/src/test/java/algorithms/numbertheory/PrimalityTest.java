package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.numbertheory.Factorization.PrimePower;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class PrimalityTest {

    @Test
    void millerRabinAgreesWithSieveAndKnownValues() {
        boolean[] sieve = Sieves.eratosthenes(200_000);
        for (int n = 0; n <= 200_000; n++) assertEquals(sieve[n], Primality.isPrime(n));
        assertTrue(Primality.isPrime(1_000_000_007L));
        assertTrue(Primality.isPrime(999_999_999_999_999_989L));
        assertTrue(Primality.isPrime(9_223_372_036_854_775_783L));
        assertFalse(Primality.isPrime(Long.MAX_VALUE));
        assertFalse(Primality.isPrime(3_215_031_751L));
        assertFalse(Primality.isPrime(3_825_123_056_546_413_051L));
        Random random = new Random(131);
        for (int iteration = 0; iteration < 3000; iteration++) {
            long n = random.nextLong(1_000_000_000_000L);
            assertEquals(Sieves.isPrimeTrial(n), Primality.isPrime(n));
        }
    }

    @Test
    void pollardRhoFactorises64BitNumbers() {
        assertTrue(Primality.factorizeLarge(1).isEmpty());
        assertEquals(List.of(new PrimePower(998_244_353L, 1), new PrimePower(1_000_000_007L, 1)),
                Primality.factorizeLarge(1_000_000_007L * 998_244_353L));
        assertEquals(List.of(new PrimePower(2_147_483_647L, 2)), Primality.factorizeLarge(4_611_686_014_132_420_609L));
        assertEquals(List.of(new PrimePower(2, 62)), Primality.factorizeLarge(1L << 62));
        Random random = new Random(132);
        for (int iteration = 0; iteration < 300; iteration++) {
            long n = 1 + random.nextLong(1_000_000_000_000L);
            assertEquals(Factorization.factorize(n), Primality.factorizeLarge(n));
        }
        for (int iteration = 0; iteration < 30; iteration++) {
            long n = 1 + random.nextLong(Long.MAX_VALUE / 2);
            long product = 1;
            for (PrimePower f : Primality.factorizeLarge(n)) {
                assertTrue(Primality.isPrime(f.prime()));
                for (int k = 0; k < f.exponent(); k++) product *= f.prime();
            }
            assertEquals(n, product);
        }
    }
}
