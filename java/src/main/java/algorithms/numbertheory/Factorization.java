package algorithms.numbertheory;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public final class Factorization {

    public record PrimePower(long prime, int exponent) {
    }

    private Factorization() {
    }

    public static List<PrimePower> factorize(long n) {
        if (n < 1) throw new IllegalArgumentException("n must be positive");
        List<PrimePower> factors = new ArrayList<>();
        for (long p = 2; p <= n / p; p++) {
            if (n % p != 0) continue;
            int exponent = 0;
            while (n % p == 0) {
                n /= p;
                exponent++;
            }
            factors.add(new PrimePower(p, exponent));
        }
        if (n > 1) factors.add(new PrimePower(n, 1));
        return factors;
    }

    public static List<PrimePower> factorizeWithSpf(int n, int[] smallestPrimeFactor) {
        if (n < 1 || n >= smallestPrimeFactor.length) throw new IndexOutOfBoundsException("n outside the sieve");
        List<PrimePower> factors = new ArrayList<>();
        while (n > 1) {
            int p = smallestPrimeFactor[n];
            int exponent = 0;
            while (n % p == 0) {
                n /= p;
                exponent++;
            }
            factors.add(new PrimePower(p, exponent));
        }
        return factors;
    }

    public static long countDivisors(List<PrimePower> factors) {
        long count = 1;
        for (PrimePower f : factors) count *= f.exponent() + 1;
        return count;
    }

    public static long sumDivisors(List<PrimePower> factors) {
        long sum = 1;
        for (PrimePower f : factors) {
            long term = 1;
            long power = 1;
            for (int k = 0; k < f.exponent(); k++) {
                power *= f.prime();
                term += power;
            }
            sum *= term;
        }
        return sum;
    }

    public static List<Long> divisors(long n) {
        if (n < 1) throw new IllegalArgumentException("n must be positive");
        List<Long> small = new ArrayList<>();
        List<Long> large = new ArrayList<>();
        for (long d = 1; d <= n / d; d++) {
            if (n % d != 0) continue;
            small.add(d);
            if (d != n / d) large.add(n / d);
        }
        Collections.reverse(large);
        small.addAll(large);
        return small;
    }

    public static int[] divisorCountsUpTo(int n) {
        int[] count = new int[Math.max(n, 0) + 1];
        for (int d = 1; d <= n; d++) {
            for (int multiple = d; multiple <= n; multiple += d) count[multiple]++;
        }
        return count;
    }
}
