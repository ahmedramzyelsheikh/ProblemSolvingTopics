package algorithms.mathematics;

import algorithms.numbertheory.ModularArithmetic;

public final class Binomial {

    private final long p;
    private final long[] factorial;
    private final long[] inverseFactorial;

    public Binomial(int maxN, long prime) {
        if (maxN < 0 || maxN >= prime) throw new IllegalArgumentException("need 0 <= maxN < p");
        p = prime;
        factorial = new long[maxN + 1];
        inverseFactorial = new long[maxN + 1];
        factorial[0] = 1;
        for (int i = 1; i <= maxN; i++) factorial[i] = factorial[i - 1] * i % p;
        inverseFactorial[maxN] = ModularArithmetic.modInversePrime(factorial[maxN], p);
        for (int i = maxN; i > 0; i--) inverseFactorial[i - 1] = inverseFactorial[i] * i % p;
    }

    public long factorial(int n) {
        return factorial[n];
    }

    public long choose(long n, long k) {
        if (k < 0 || n < 0 || k > n) return 0;
        if (n >= factorial.length) throw new IndexOutOfBoundsException("n exceeds the table");
        return factorial[(int) n] * inverseFactorial[(int) k] % p * inverseFactorial[(int) (n - k)] % p;
    }

    public long arrangements(long n, long k) {
        if (k < 0 || n < 0 || k > n) return 0;
        return factorial[(int) n] * inverseFactorial[(int) (n - k)] % p;
    }

    public long starsAndBars(long items, long boxes) {
        if (boxes == 0) return items == 0 ? 1 : 0;
        return choose(items + boxes - 1, boxes - 1);
    }

    public static long lucas(long n, long k, long p) {
        if (k < 0 || k > n) return 0;
        if (p > 1_000_000) throw new IllegalArgumentException("Lucas needs a small prime");
        Binomial small = new Binomial((int) (p - 1), p);
        long result = 1;
        while (n > 0 || k > 0) {
            long ni = n % p;
            long ki = k % p;
            if (ki > ni) return 0;
            result = result * small.choose(ni, ki) % p;
            n /= p;
            k /= p;
        }
        return result;
    }

    public static long[][] pascalTriangle(int rows) {
        if (rows < 0 || rows > 62) throw new IllegalArgumentException("need 0 <= rows <= 62");
        long[][] c = new long[rows + 1][];
        for (int n = 0; n <= rows; n++) {
            c[n] = new long[n + 1];
            c[n][0] = 1;
            c[n][n] = 1;
            for (int k = 1; k < n; k++) c[n][k] = c[n - 1][k - 1] + c[n - 1][k];
        }
        return c;
    }
}
