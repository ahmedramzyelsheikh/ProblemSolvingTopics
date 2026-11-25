namespace ProblemSolving.Algorithms.NumberTheory;

public static class ModularArithmetic
{
    public static long MulMod(long a, long b, long m) => (long)((Int128)a * b % m);

    public static long ModPow(long baseValue, long exponent, long m)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(m, 1);
        ArgumentOutOfRangeException.ThrowIfNegative(exponent);
        baseValue %= m;
        if (baseValue < 0) baseValue += m;
        var result = 1 % m;
        while (exponent > 0)
        {
            if ((exponent & 1) == 1) result = MulMod(result, baseValue, m);
            baseValue = MulMod(baseValue, baseValue, m);
            exponent >>= 1;
        }
        return result;
    }

    public static long? ModInverse(long a, long m)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(m, 1);
        var (g, x, _) = Gcd.Extended((a % m + m) % m, m);
        if (g != 1) return null;
        return (x % m + m) % m;
    }

    public static long ModInversePrime(long a, long p)
    {
        if (a % p == 0) throw new DivideByZeroException("Zero has no inverse.");
        return ModPow(a, p - 2, p);
    }

    public static long[] InversesUpTo(int n, long p)
    {
        if (n < 1 || n >= p) throw new ArgumentOutOfRangeException(nameof(n), "Need 1 <= n < p.");
        var inverse = new long[n + 1];
        inverse[1] = 1;
        for (var i = 2; i <= n; i++) inverse[i] = (p - p / i * inverse[p % i] % p) % p;
        return inverse;
    }
}
