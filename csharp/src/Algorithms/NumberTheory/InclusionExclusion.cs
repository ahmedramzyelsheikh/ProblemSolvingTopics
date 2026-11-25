using System.Numerics;

namespace ProblemSolving.Algorithms.NumberTheory;

public static class InclusionExclusion
{
    public static long CountDivisibleByAny(long n, IReadOnlyList<long> divisors)
    {
        if (divisors.Count > 25) throw new ArgumentException("At most 25 divisors.", nameof(divisors));
        if (divisors.Any(d => d <= 0)) throw new ArgumentException("Divisors must be positive.", nameof(divisors));
        long total = 0;
        for (var mask = 1; mask < 1 << divisors.Count; mask++)
        {
            Int128 l = 1;
            for (var i = 0; i < divisors.Count && l <= n; i++)
                if ((mask >> i & 1) == 1) l = l / Gcd.Of((long)l, divisors[i]) * divisors[i];
            if (l > n) continue;
            var count = n / (long)l;
            total += BitOperations.PopCount((uint)mask) % 2 == 1 ? count : -count;
        }
        return total;
    }

    public static long CountCoprimeUpTo(long n, long x)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(x, 1);
        if (n < 1) return 0;
        return n - CountDivisibleByAny(n, Factorization.Factorize(x).Select(f => f.Prime).ToArray());
    }

    public static long Derangements(int n)
    {
        if (n is < 0 or > 20) throw new ArgumentOutOfRangeException(nameof(n), "Need 0 <= n <= 20.");
        long factorial = 1;
        for (var i = 2; i <= n; i++) factorial *= i;
        long total = 0, term = factorial;
        for (var k = 0; k <= n; k++)
        {
            total += k % 2 == 0 ? term : -term;
            if (k < n) term /= k + 1;
        }
        return total;
    }
}
