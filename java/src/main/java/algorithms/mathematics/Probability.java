package algorithms.mathematics;

import algorithms.numbertheory.ModularArithmetic;

public final class Probability {

    private Probability() {
    }

    public static long fractionMod(long numerator, long denominator, long p) {
        return Math.floorMod(numerator, p) * ModularArithmetic.modInversePrime(Math.floorMod(denominator, p), p) % p;
    }

    public static double couponCollectorExpected(int n) {
        if (n < 1) throw new IllegalArgumentException("n must be positive");
        double harmonic = 0;
        for (int k = 1; k <= n; k++) harmonic += 1.0 / k;
        return n * harmonic;
    }

    public static long couponCollectorMod(int n, long p) {
        if (n < 1) throw new IllegalArgumentException("n must be positive");
        long harmonic = 0;
        for (int k = 1; k <= n; k++) harmonic = (harmonic + ModularArithmetic.modInversePrime(k, p)) % p;
        return harmonic * (n % p) % p;
    }

    public static double expectedMaximumOfDice(int faces, int dice) {
        if (faces < 1 || dice < 1) throw new IllegalArgumentException("need faces >= 1 and dice >= 1");
        double expected = 0;
        for (int m = 1; m <= faces; m++) {
            expected += m * (Math.pow((double) m / faces, dice) - Math.pow((double) (m - 1) / faces, dice));
        }
        return expected;
    }

    public static double expectedInversions(int n) {
        if (n < 0) throw new IllegalArgumentException("n must be non-negative");
        return (double) n * (n - 1) / 4.0;
    }
}
