package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.List;
import java.util.Set;
import org.junit.jupiter.api.Test;

class SievesTest {

    @Test
    void primalityAndSievesAgree() {
        boolean[] isPrime = Sieves.eratosthenes(10000);
        Sieves.LinearSieve linear = Sieves.linear(10000);
        for (int n = 0; n <= 10000; n++) {
            assertEquals(Sieves.isPrimeTrial(n), isPrime[n]);
            if (n < 2) continue;
            int p = linear.smallestPrimeFactor()[n];
            assertEquals(Sieves.isPrimeTrial(n), p == n);
            assertEquals(0, n % p);
            assertTrue(Sieves.isPrimeTrial(p));
        }
        assertEquals(List.of(2, 3, 5, 7, 11, 13, 17, 19, 23, 29), Sieves.primesUpTo(30));
        assertEquals(78498, Sieves.primesUpTo(1_000_000).size());
        assertEquals(Sieves.primesUpTo(10000), linear.primes());
        assertTrue(Sieves.isPrimeTrial(1_000_000_007L));
        assertFalse(Sieves.isPrimeTrial(3_000_000_021L));
    }

    @Test
    void segmentedSieve() {
        assertEquals(List.of(11L, 13L, 17L, 19L, 23L, 29L), Sieves.segmented(10, 30));
        assertTrue(Sieves.segmented(0, 1).isEmpty());
        assertEquals(List.of(2L), Sieves.segmented(2, 2));
        long low = 1_000_000_000_000L;
        Set<Long> primes = new HashSet<>(Sieves.segmented(low, low + 1000));
        for (long x = low; x <= low + 1000; x++) assertEquals(Sieves.isPrimeTrial(x), primes.contains(x));
    }
}
