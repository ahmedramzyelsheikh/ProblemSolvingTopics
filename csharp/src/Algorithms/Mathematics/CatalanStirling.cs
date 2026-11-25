using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Mathematics;

public static class CatalanStirling
{
    public static long[] Catalan(int n, long p)
    {
        var binomial = new Binomial(2 * n, p);
        var catalan = new long[n + 1];
        for (var i = 0; i <= n; i++) catalan[i] = binomial.Choose(2 * i, i) * ModularArithmetic.ModInversePrime(i + 1, p) % p;
        return catalan;
    }

    public static long[][] StirlingSecondKind(int n, long p)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var s = Square(n);
        s[0][0] = 1;
        for (var i = 1; i <= n; i++)
            for (var k = 1; k <= i; k++) s[i][k] = (s[i - 1][k - 1] + k * s[i - 1][k]) % p;
        return s;
    }

    public static long[][] StirlingFirstKind(int n, long p)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var c = Square(n);
        c[0][0] = 1;
        for (var i = 1; i <= n; i++)
            for (var k = 1; k <= i; k++) c[i][k] = (c[i - 1][k - 1] + (long)(i - 1) * c[i - 1][k]) % p;
        return c;
    }

    public static long[] Bell(int n, long p)
    {
        var s = StirlingSecondKind(n, p);
        var bell = new long[n + 1];
        for (var i = 0; i <= n; i++)
            for (var k = 0; k <= i; k++) bell[i] = (bell[i] + s[i][k]) % p;
        return bell;
    }

    private static long[][] Square(int n)
    {
        var table = new long[n + 1][];
        for (var i = 0; i <= n; i++) table[i] = new long[n + 1];
        return table;
    }
}
