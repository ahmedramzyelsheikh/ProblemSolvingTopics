package algorithms.numbertheory;

import algorithms.numbertheory.Factorization.PrimePower;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public final class Primality {

    private static final long[] BASES = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

    private Primality() {
    }

    static long mulMod(long a, long b, long m) {
        if (Math.multiplyHigh(a, b) == 0 && a * b >= 0) return a * b % m;
        long result = 0;
        while (b > 0) {
            if ((b & 1) == 1) result = result >= m - a ? result - (m - a) : result + a;
            a = a >= m - a ? a - (m - a) : a + a;
            b >>= 1;
        }
        return result;
    }

    static long powMod(long base, long exponent, long m) {
        long result = 1 % m;
        base %= m;
        while (exponent > 0) {
            if ((exponent & 1) == 1) result = mulMod(result, base, m);
            base = mulMod(base, base, m);
            exponent >>= 1;
        }
        return result;
    }

    public static boolean isPrime(long n) {
        if (n < 2) return false;
        for (long p : BASES) if (n % p == 0) return n == p;
        long d = n - 1;
        int s = 0;
        while ((d & 1) == 0) {
            d >>= 1;
            s++;
        }
        for (long a : BASES) {
            long x = powMod(a, d, n);
            if (x == 1 || x == n - 1) continue;
            boolean witness = true;
            for (int r = 1; r < s; r++) {
                x = mulMod(x, x, n);
                if (x == n - 1) {
                    witness = false;
                    break;
                }
            }
            if (witness) return false;
        }
        return true;
    }

    public static long pollardRho(long n) {
        if (n % 2 == 0) return 2;
        for (long c = 1; ; c++) {
            long x = 2;
            long y = 2;
            long d = 1;
            while (d == 1) {
                x = (mulMod(x, x, n) + c) % n;
                y = (mulMod(y, y, n) + c) % n;
                y = (mulMod(y, y, n) + c) % n;
                d = Gcd.of(x - y, n);
            }
            if (d != n) return d;
        }
    }

    public static List<PrimePower> factorizeLarge(long n) {
        if (n < 1) throw new IllegalArgumentException("n must be positive");
        List<Long> primes = new ArrayList<>();
        for (long p = 2; p < 1000 && p <= n; p++) {
            while (n % p == 0) {
                primes.add(p);
                n /= p;
            }
        }
        collect(n, primes);
        Collections.sort(primes);
        List<PrimePower> factors = new ArrayList<>();
        for (long p : primes) {
            if (!factors.isEmpty() && factors.getLast().prime() == p) {
                PrimePower last = factors.removeLast();
                factors.add(new PrimePower(p, last.exponent() + 1));
            } else {
                factors.add(new PrimePower(p, 1));
            }
        }
        return factors;
    }

    private static void collect(long n, List<Long> output) {
        if (n == 1) return;
        if (isPrime(n)) {
            output.add(n);
            return;
        }
        long d = pollardRho(n);
        collect(d, output);
        collect(n / d, output);
    }
}
