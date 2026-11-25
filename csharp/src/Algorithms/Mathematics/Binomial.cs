using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Mathematics;

public sealed class Binomial
{
    private readonly long _p;
    private readonly long[] _factorial;
    private readonly long[] _inverseFactorial;

    public Binomial(int maxN, long prime)
    {
        if (maxN < 0 || maxN >= prime) throw new ArgumentOutOfRangeException(nameof(maxN), "Need 0 <= maxN < p.");
        _p = prime;
        _factorial = new long[maxN + 1];
        _inverseFactorial = new long[maxN + 1];
        _factorial[0] = 1;
        for (var i = 1; i <= maxN; i++) _factorial[i] = _factorial[i - 1] * i % _p;
        _inverseFactorial[maxN] = ModularArithmetic.ModInversePrime(_factorial[maxN], _p);
        for (var i = maxN; i > 0; i--) _inverseFactorial[i - 1] = _inverseFactorial[i] * i % _p;
    }

    public long Factorial(int n) => _factorial[n];

    public long Choose(long n, long k)
    {
        if (k < 0 || n < 0 || k > n) return 0;
        if (n >= _factorial.Length) throw new ArgumentOutOfRangeException(nameof(n), "n exceeds the table.");
        return _factorial[n] * _inverseFactorial[k] % _p * _inverseFactorial[n - k] % _p;
    }

    public long Arrangements(long n, long k)
    {
        if (k < 0 || n < 0 || k > n) return 0;
        return _factorial[n] * _inverseFactorial[n - k] % _p;
    }

    public long StarsAndBars(long items, long boxes)
    {
        if (boxes == 0) return items == 0 ? 1 : 0;
        return Choose(items + boxes - 1, boxes - 1);
    }

    public static long Lucas(long n, long k, long p)
    {
        if (k < 0 || k > n) return 0;
        if (p > 1_000_000) throw new ArgumentOutOfRangeException(nameof(p), "Lucas needs a small prime.");
        var small = new Binomial((int)(p - 1), p);
        long result = 1;
        while (n > 0 || k > 0)
        {
            var ni = n % p;
            var ki = k % p;
            if (ki > ni) return 0;
            result = result * small.Choose(ni, ki) % p;
            n /= p;
            k /= p;
        }
        return result;
    }

    public static long[][] PascalTriangle(int rows)
    {
        if (rows < 0 || rows > 62) throw new ArgumentOutOfRangeException(nameof(rows), "Need 0 <= rows <= 62.");
        var c = new long[rows + 1][];
        for (var n = 0; n <= rows; n++)
        {
            c[n] = new long[n + 1];
            c[n][0] = c[n][n] = 1;
            for (var k = 1; k < n; k++) c[n][k] = c[n - 1][k - 1] + c[n - 1][k];
        }
        return c;
    }
}
