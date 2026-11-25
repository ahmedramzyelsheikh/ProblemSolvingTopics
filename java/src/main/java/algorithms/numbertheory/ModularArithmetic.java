package algorithms.numbertheory;

import java.math.BigInteger;
import java.util.OptionalLong;

public final class ModularArithmetic {

    private static final long SAFE_FACTOR = 3_037_000_499L;

    private ModularArithmetic() {
    }

    public static long mulMod(long a, long b, long m) {
        if (a <= SAFE_FACTOR && b <= SAFE_FACTOR) return a * b % m;
        return BigInteger.valueOf(a).multiply(BigInteger.valueOf(b)).mod(BigInteger.valueOf(m)).longValue();
    }

    public static long modPow(long base, long exponent, long m) {
        if (m < 1) throw new IllegalArgumentException("modulus must be positive");
        if (exponent < 0) throw new IllegalArgumentException("exponent must be non-negative");
        base = Math.floorMod(base, m);
        long result = 1 % m;
        while (exponent > 0) {
            if ((exponent & 1) == 1) result = mulMod(result, base, m);
            base = mulMod(base, base, m);
            exponent >>= 1;
        }
        return result;
    }

    public static OptionalLong modInverse(long a, long m) {
        if (m < 1) throw new IllegalArgumentException("modulus must be positive");
        Gcd.Extended e = Gcd.extended(Math.floorMod(a, m), m);
        if (e.g() != 1) return OptionalLong.empty();
        return OptionalLong.of(Math.floorMod(e.x(), m));
    }

    public static long modInversePrime(long a, long p) {
        if (a % p == 0) throw new ArithmeticException("zero has no inverse");
        return modPow(a, p - 2, p);
    }

    public static long[] inversesUpTo(int n, long p) {
        if (n < 1 || n >= p) throw new IllegalArgumentException("need 1 <= n < p");
        long[] inverse = new long[n + 1];
        inverse[1] = 1;
        for (int i = 2; i <= n; i++) inverse[i] = (p - mulMod(p / i, inverse[(int) (p % i)], p)) % p;
        return inverse;
    }
}
