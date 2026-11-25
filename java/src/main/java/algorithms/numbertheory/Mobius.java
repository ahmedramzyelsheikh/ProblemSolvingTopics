package algorithms.numbertheory;

import java.util.ArrayList;
import java.util.List;

public final class Mobius {

    private Mobius() {
    }

    public static int[] upTo(int n) {
        if (n < 0) throw new IllegalArgumentException("n must be non-negative");
        int[] mu = new int[n + 1];
        boolean[] composite = new boolean[n + 1];
        List<Integer> primes = new ArrayList<>();
        if (n >= 1) mu[1] = 1;
        for (int i = 2; i <= n; i++) {
            if (!composite[i]) {
                primes.add(i);
                mu[i] = -1;
            }
            for (int p : primes) {
                long product = (long) p * i;
                if (product > n) break;
                composite[(int) product] = true;
                if (i % p == 0) {
                    mu[(int) product] = 0;
                    break;
                }
                mu[(int) product] = -mu[i];
            }
        }
        return mu;
    }

    public static int of(long n) {
        List<Factorization.PrimePower> factors = Factorization.factorize(n);
        for (Factorization.PrimePower f : factors) if (f.exponent() > 1) return 0;
        return factors.size() % 2 == 0 ? 1 : -1;
    }

    public static long countCoprimePairs(int[] values) {
        if (values.length == 0) return 0;
        int largest = 0;
        for (int v : values) {
            if (v < 1) throw new IllegalArgumentException("values must be positive");
            largest = Math.max(largest, v);
        }
        long[] count = new long[largest + 1];
        for (int v : values) count[v]++;
        int[] mu = upTo(largest);
        long total = 0;
        for (int d = 1; d <= largest; d++) {
            if (mu[d] == 0) continue;
            long multiples = 0;
            for (int k = d; k <= largest; k += d) multiples += count[k];
            total += mu[d] * (multiples * (multiples - 1) / 2);
        }
        return total;
    }

    public static long countCoprimeOrderedPairsUpTo(int n) {
        int[] mu = upTo(n);
        long total = 0;
        for (int d = 1; d <= n; d++) {
            long q = n / d;
            total += mu[d] * q * q;
        }
        return total;
    }
}
