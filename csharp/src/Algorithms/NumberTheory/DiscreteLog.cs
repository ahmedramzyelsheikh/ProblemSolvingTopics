namespace ProblemSolving.Algorithms.NumberTheory;

public static class DiscreteLog
{
    public static long? Solve(long a, long b, long m)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(m, 1);
        a = (a % m + m) % m;
        b = (b % m + m) % m;
        if (m == 1) return 0;
        long k = 1, shift = 0;
        for (var g = Gcd.Of(a, m); g > 1; g = Gcd.Of(a, m))
        {
            if (b == k) return shift;
            if (b % g != 0) return null;
            b /= g;
            m /= g;
            shift++;
            k = ModularArithmetic.MulMod(k, a / g, m);
        }
        if (b == k % m) return shift;
        var n = (long)Math.Sqrt(m) + 1;
        long giant = 1;
        for (var i = 0; i < n; i++) giant = ModularArithmetic.MulMod(giant, a, m);
        var baby = new Dictionary<long, long>();
        for (long q = 0, current = b; q <= n; q++)
        {
            baby[current] = q;
            current = ModularArithmetic.MulMod(current, a, m);
        }
        for (long p = 1, current = k % m; p <= n; p++)
        {
            current = ModularArithmetic.MulMod(current, giant, m);
            if (baby.TryGetValue(current, out var q)) return n * p - q + shift;
        }
        return null;
    }
}
