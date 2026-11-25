package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import algorithms.numbertheory.ModularArithmetic;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BinomialTest {

    private static final long MOD = 1_000_000_007L;

    @Test
    void chooseModuloAPrime() {
        Binomial binomial = new Binomial(1_000_000, MOD);
        assertEquals(10, binomial.choose(5, 2));
        assertEquals(0, binomial.choose(5, 7));
        assertEquals(0, binomial.choose(5, -1));
        assertEquals(996_692_777L, binomial.choose(1_000_000, 500_000));
        assertEquals(20, binomial.arrangements(5, 2));
        assertEquals(4, binomial.starsAndBars(3, 2));
        assertEquals(1, binomial.starsAndBars(0, 0));
        assertEquals(0, binomial.starsAndBars(5, 0));
        long[][] pascal = Binomial.pascalTriangle(62);
        for (int n = 0; n <= 62; n++)
            for (int k = 0; k <= n; k++) assertEquals(pascal[n][k] % MOD, binomial.choose(n, k));
        assertEquals(465428353255261088L, pascal[62][31]);
        assertThrows(IllegalArgumentException.class, () -> Binomial.pascalTriangle(63));
    }

    @Test
    void lucasMatchesPascal() {
        long[][] pascal = Binomial.pascalTriangle(60);
        for (long p : new long[] {2, 3, 5, 7, 13})
            for (int n = 0; n <= 60; n++)
                for (int k = 0; k <= n; k++) assertEquals(pascal[n][k] % p, Binomial.lucas(n, k, p));
        assertEquals(1_000_000_000_000_000_000L % 7, Binomial.lucas(1_000_000_000_000_000_000L, 1, 7));
        assertEquals(0, Binomial.lucas(10, 3, 2));
        assertEquals(1, Binomial.lucas(7, 3, 2));
        Random random = new Random(161);
        long prime = 1009;
        for (int iteration = 0; iteration < 200; iteration++) {
            long n = random.nextInt(3000);
            long k = random.nextInt((int) n + 1);
            long numerator = 1;
            long denominator = 1;
            for (long i = 0; i < k; i++) numerator = numerator * ((n - i) % prime) % prime;
            for (long i = 1; i <= k; i++) denominator = denominator * (i % prime) % prime;
            if (denominator != 0) {
                assertEquals(numerator * ModularArithmetic.modInversePrime(denominator, prime) % prime, Binomial.lucas(n, k, prime));
            }
        }
    }
}
