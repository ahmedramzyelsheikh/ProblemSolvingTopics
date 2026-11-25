namespace ProblemSolving.Algorithms.NumberTheory;

public static class PrimitiveRoots
{
    public static long MultiplicativeOrder(long a, long m)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(m, 1);
        a = (a % m + m) % m;
        if (Gcd.Of(a, m) != 1) throw new ArgumentException("a must be coprime to m.", nameof(a));
        var order = Totient.Phi(m);
        foreach (var (p, e) in Factorization.Factorize(order))
            for (var i = 0; i < e && order % p == 0 && ModularArithmetic.ModPow(a, order / p, m) == 1 % m; i++)
                order /= p;
        return order;
    }

    public static bool HasPrimitiveRoot(long m)
    {
        if (m < 1) return false;
        if (m <= 4) return true;
        if (m % 4 == 0) return false;
        if (m % 2 == 0) m /= 2;
        var factors = Factorization.Factorize(m);
        return factors.Count == 1 && factors[0].Prime != 2;
    }

    public static long? Find(long m)
    {
        if (!HasPrimitiveRoot(m)) return null;
        if (m <= 2) return m - 1;
        if (m == 4) return 3;
        var phi = Totient.Phi(m);
        var primes = Factorization.Factorize(phi).Select(f => f.Prime).ToArray();
        for (long g = 2; g < m; g++)
        {
            if (Gcd.Of(g, m) != 1) continue;
            if (primes.All(p => ModularArithmetic.ModPow(g, phi / p, m) != 1)) return g;
        }
        return null;
    }
}
