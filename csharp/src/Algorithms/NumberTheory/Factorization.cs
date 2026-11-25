namespace ProblemSolving.Algorithms.NumberTheory;

public readonly record struct PrimePower(long Prime, int Exponent);

public static class Factorization
{
    public static List<PrimePower> Factorize(long n)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        var factors = new List<PrimePower>();
        for (long p = 2; p <= n / p; p++)
        {
            if (n % p != 0) continue;
            var exponent = 0;
            while (n % p == 0)
            {
                n /= p;
                exponent++;
            }
            factors.Add(new PrimePower(p, exponent));
        }
        if (n > 1) factors.Add(new PrimePower(n, 1));
        return factors;
    }

    public static List<PrimePower> FactorizeWithSpf(int n, IReadOnlyList<int> smallestPrimeFactor)
    {
        if (n < 1 || n >= smallestPrimeFactor.Count) throw new ArgumentOutOfRangeException(nameof(n), "n outside the sieve.");
        var factors = new List<PrimePower>();
        while (n > 1)
        {
            var p = smallestPrimeFactor[n];
            var exponent = 0;
            while (n % p == 0)
            {
                n /= p;
                exponent++;
            }
            factors.Add(new PrimePower(p, exponent));
        }
        return factors;
    }

    public static long CountDivisors(IEnumerable<PrimePower> factors) =>
        factors.Aggregate(1L, (count, f) => count * (f.Exponent + 1));

    public static long SumDivisors(IEnumerable<PrimePower> factors)
    {
        long sum = 1;
        foreach (var (p, e) in factors)
        {
            long term = 1, power = 1;
            for (var k = 0; k < e; k++)
            {
                power *= p;
                term += power;
            }
            sum *= term;
        }
        return sum;
    }

    public static List<long> Divisors(long n)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        var small = new List<long>();
        var large = new List<long>();
        for (long d = 1; d <= n / d; d++)
        {
            if (n % d != 0) continue;
            small.Add(d);
            if (d != n / d) large.Add(n / d);
        }
        large.Reverse();
        small.AddRange(large);
        return small;
    }

    public static int[] DivisorCountsUpTo(int n)
    {
        var count = new int[Math.Max(n, 0) + 1];
        for (var d = 1; d <= n; d++)
            for (var multiple = d; multiple <= n; multiple += d) count[multiple]++;
        return count;
    }
}
