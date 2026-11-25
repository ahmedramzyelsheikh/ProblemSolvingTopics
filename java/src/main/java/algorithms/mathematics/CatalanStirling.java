package algorithms.mathematics;

import algorithms.numbertheory.ModularArithmetic;

public final class CatalanStirling {

    private CatalanStirling() {
    }

    public static long[] catalan(int n, long p) {
        Binomial binomial = new Binomial(2 * n, p);
        long[] catalan = new long[n + 1];
        for (int i = 0; i <= n; i++) catalan[i] = binomial.choose(2L * i, i) * ModularArithmetic.modInversePrime(i + 1, p) % p;
        return catalan;
    }

    public static long[][] stirlingSecondKind(int n, long p) {
        if (n < 0) throw new IllegalArgumentException("n must be non-negative");
        long[][] s = new long[n + 1][n + 1];
        s[0][0] = 1;
        for (int i = 1; i <= n; i++)
            for (int k = 1; k <= i; k++) s[i][k] = (s[i - 1][k - 1] + k * s[i - 1][k]) % p;
        return s;
    }

    public static long[][] stirlingFirstKind(int n, long p) {
        if (n < 0) throw new IllegalArgumentException("n must be non-negative");
        long[][] c = new long[n + 1][n + 1];
        c[0][0] = 1;
        for (int i = 1; i <= n; i++)
            for (int k = 1; k <= i; k++) c[i][k] = (c[i - 1][k - 1] + (long) (i - 1) * c[i - 1][k]) % p;
        return c;
    }

    public static long[] bell(int n, long p) {
        long[][] s = stirlingSecondKind(n, p);
        long[] bell = new long[n + 1];
        for (int i = 0; i <= n; i++)
            for (int k = 0; k <= i; k++) bell[i] = (bell[i] + s[i][k]) % p;
        return bell;
    }
}
