namespace ProblemSolving.Algorithms.NumberTheory;

public static class Mobius
{
    public static int[] UpTo(int n)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var mu = new int[n + 1];
        var composite = new bool[n + 1];
        var primes = new List<int>();
        if (n >= 1) mu[1] = 1;
        for (var i = 2; i <= n; i++)
        {
            if (!composite[i])
            {
                primes.Add(i);
                mu[i] = -1;
            }
            foreach (var p in primes)
            {
                var product = (long)p * i;
                if (product > n) break;
                composite[product] = true;
                if (i % p == 0)
                {
                    mu[product] = 0;
                    break;
                }
                mu[product] = -mu[i];
            }
        }
        return mu;
    }

    public static int Of(long n)
    {
        var factors = Factorization.Factorize(n);
        if (factors.Any(f => f.Exponent > 1)) return 0;
        return factors.Count % 2 == 0 ? 1 : -1;
    }

    public static long CountCoprimePairs(IReadOnlyList<int> values)
    {
        if (values.Count == 0) return 0;
        if (values.Min() < 1) throw new ArgumentException("Values must be positive.", nameof(values));
        var largest = values.Max();
        var count = new long[largest + 1];
        foreach (var v in values) count[v]++;
        var mu = UpTo(largest);
        long total = 0;
        for (var d = 1; d <= largest; d++)
        {
            if (mu[d] == 0) continue;
            long multiples = 0;
            for (var k = d; k <= largest; k += d) multiples += count[k];
            total += mu[d] * (multiples * (multiples - 1) / 2);
        }
        return total;
    }

    public static long CountCoprimeOrderedPairsUpTo(int n)
    {
        var mu = UpTo(n);
        long total = 0;
        for (var d = 1; d <= n; d++)
        {
            long q = n / d;
            total += mu[d] * q * q;
        }
        return total;
    }
}
