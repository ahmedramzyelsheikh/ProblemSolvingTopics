package algorithms.numbertheory;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.numbertheory.Factorization.PrimePower;
import java.util.List;
import org.junit.jupiter.api.Test;

class FactorizationTest {

    @Test
    void factorizationAndDivisorFunctions() {
        assertEquals(List.of(new PrimePower(2, 3), new PrimePower(3, 2), new PrimePower(5, 1)), Factorization.factorize(360));
        assertTrue(Factorization.factorize(1).isEmpty());
        assertEquals(List.of(new PrimePower(999_999_999_989L, 1)), Factorization.factorize(999_999_999_989L));
        assertEquals(24, Factorization.countDivisors(Factorization.factorize(360)));
        assertEquals(1170, Factorization.sumDivisors(Factorization.factorize(360)));
        assertEquals(List.of(1L, 2L, 3L, 4L, 6L, 9L, 12L, 18L, 36L), Factorization.divisors(36));
        int[] spf = Sieves.linear(5000).smallestPrimeFactor();
        int[] counts = Factorization.divisorCountsUpTo(5000);
        for (int n = 1; n <= 5000; n++) {
            List<PrimePower> factors = Factorization.factorize(n);
            assertEquals(factors, Factorization.factorizeWithSpf(n, spf));
            List<Long> divisors = Factorization.divisors(n);
            assertEquals(divisors.size(), Factorization.countDivisors(factors));
            assertEquals(divisors.size(), counts[n]);
            assertEquals(divisors.stream().mapToLong(Long::longValue).sum(), Factorization.sumDivisors(factors));
            long product = 1;
            for (PrimePower f : factors) for (int k = 0; k < f.exponent(); k++) product *= f.prime();
            assertEquals(n, product);
        }
    }
}
