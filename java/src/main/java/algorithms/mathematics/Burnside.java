package algorithms.mathematics;

import algorithms.numbertheory.Factorization;
import algorithms.numbertheory.ModularArithmetic;
import algorithms.numbertheory.Totient;

public final class Burnside {

    private Burnside() {
    }

    public static long countNecklaces(long n, long colors, long p) {
        if (n < 1 || colors < 0) throw new IllegalArgumentException("need n >= 1 and colors >= 0");
        long total = 0;
        for (long d : Factorization.divisors(n)) {
            total = (total + Totient.phi(d) % p * ModularArithmetic.modPow(colors, n / d, p)) % p;
        }
        return total * ModularArithmetic.modInversePrime(n % p, p) % p;
    }

    public static long countBracelets(long n, long colors, long p) {
        if (n < 1 || colors < 0) throw new IllegalArgumentException("need n >= 1 and colors >= 0");
        long rotations = countNecklaces(n, colors, p) * (n % p) % p;
        long reflections;
        if (n % 2 == 1) {
            reflections = n % p * ModularArithmetic.modPow(colors, (n + 1) / 2, p) % p;
        } else {
            long half = n / 2 % p;
            reflections = (half * ModularArithmetic.modPow(colors, n / 2, p) + half * ModularArithmetic.modPow(colors, n / 2 + 1, p)) % p;
        }
        return (rotations + reflections) % p * ModularArithmetic.modInversePrime(2 * n % p, p) % p;
    }
}
