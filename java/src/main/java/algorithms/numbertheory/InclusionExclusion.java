package algorithms.numbertheory;

import java.math.BigInteger;
import java.util.List;

public final class InclusionExclusion {

    private InclusionExclusion() {
    }

    public static long countDivisibleByAny(long n, long[] divisors) {
        if (divisors.length > 25) throw new IllegalArgumentException("at most 25 divisors");
        for (long d : divisors) if (d <= 0) throw new IllegalArgumentException("divisors must be positive");
        BigInteger limit = BigInteger.valueOf(n);
        long total = 0;
        for (int mask = 1; mask < 1 << divisors.length; mask++) {
            BigInteger l = BigInteger.ONE;
            for (int i = 0; i < divisors.length && l.compareTo(limit) <= 0; i++) {
                if ((mask >> i & 1) == 1) {
                    BigInteger d = BigInteger.valueOf(divisors[i]);
                    l = l.divide(l.gcd(d)).multiply(d);
                }
            }
            if (l.compareTo(limit) > 0) continue;
            long count = n / l.longValue();
            total += Integer.bitCount(mask) % 2 == 1 ? count : -count;
        }
        return total;
    }

    public static long countCoprimeUpTo(long n, long x) {
        if (x < 1) throw new IllegalArgumentException("x must be positive");
        if (n < 1) return 0;
        List<Factorization.PrimePower> factors = Factorization.factorize(x);
        long[] primes = new long[factors.size()];
        for (int i = 0; i < primes.length; i++) primes[i] = factors.get(i).prime();
        return n - countDivisibleByAny(n, primes);
    }

    public static long derangements(int n) {
        if (n < 0 || n > 20) throw new IllegalArgumentException("need 0 <= n <= 20");
        long factorial = 1;
        for (int i = 2; i <= n; i++) factorial *= i;
        long total = 0;
        long term = factorial;
        for (int k = 0; k <= n; k++) {
            total += k % 2 == 0 ? term : -term;
            if (k < n) term /= k + 1;
        }
        return total;
    }
}
