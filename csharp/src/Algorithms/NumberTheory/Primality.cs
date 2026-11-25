namespace ProblemSolving.Algorithms.NumberTheory;

public static class Primality
{
    private static readonly ulong[] Bases = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37];

    public static bool IsPrime(long value)
    {
        if (value < 2) return false;
        var n = (ulong)value;
        foreach (var p in Bases)
            if (n % p == 0) return n == p;
        var d = n - 1;
        var s = 0;
        while ((d & 1) == 0)
        {
            d >>= 1;
            s++;
        }
        foreach (var a in Bases)
        {
            var x = PowMod(a, d, n);
            if (x == 1 || x == n - 1) continue;
            var witness = true;
            for (var r = 1; r < s; r++)
            {
                x = MulMod(x, x, n);
                if (x != n - 1) continue;
                witness = false;
                break;
            }
            if (witness) return false;
        }
        return true;
    }

    public static long PollardRho(long value)
    {
        var n = (ulong)value;
        if (n % 2 == 0) return 2;
        for (ulong c = 1; ; c++)
        {
            ulong F(ulong x) => (MulMod(x, x, n) + c) % n;
            ulong x = 2, y = 2, d = 1;
            while (d == 1)
            {
                x = F(x);
                y = F(F(y));
                d = Gcd(x > y ? x - y : y - x, n);
            }
            if (d != n) return (long)d;
        }
    }

    public static List<PrimePower> FactorizeLarge(long n)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        var primes = new List<long>();
        for (long p = 2; p < 1000 && p <= n; p++)
        {
            while (n % p == 0)
            {
                primes.Add(p);
                n /= p;
            }
        }
        Collect(n, primes);
        return primes.Order().GroupBy(p => p).Select(g => new PrimePower(g.Key, g.Count())).ToList();

        static void Collect(long n, List<long> output)
        {
            if (n == 1) return;
            if (IsPrime(n))
            {
                output.Add(n);
                return;
            }
            var d = PollardRho(n);
            Collect(d, output);
            Collect(n / d, output);
        }
    }

    private static ulong MulMod(ulong a, ulong b, ulong m) => (ulong)((UInt128)a * b % m);

    private static ulong PowMod(ulong baseValue, ulong exponent, ulong m)
    {
        var result = 1 % m;
        baseValue %= m;
        while (exponent > 0)
        {
            if ((exponent & 1) == 1) result = MulMod(result, baseValue, m);
            baseValue = MulMod(baseValue, baseValue, m);
            exponent >>= 1;
        }
        return result;
    }

    private static ulong Gcd(ulong a, ulong b)
    {
        while (b != 0) (a, b) = (b, a % b);
        return a;
    }
}
