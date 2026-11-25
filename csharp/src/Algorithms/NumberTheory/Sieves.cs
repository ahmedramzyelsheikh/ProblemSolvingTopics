namespace ProblemSolving.Algorithms.NumberTheory;

public sealed record LinearSieveResult(int[] SmallestPrimeFactor, List<int> Primes);

public static class Sieves
{
    public static bool IsPrimeTrial(long n)
    {
        if (n < 2) return false;
        if (n % 2 == 0) return n == 2;
        for (long d = 3; d <= n / d; d += 2)
            if (n % d == 0) return false;
        return true;
    }

    public static bool[] Eratosthenes(int n)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var isPrime = new bool[n + 1];
        Array.Fill(isPrime, true);
        isPrime[0] = false;
        if (n >= 1) isPrime[1] = false;
        for (long p = 2; p * p <= n; p++)
        {
            if (!isPrime[p]) continue;
            for (var multiple = p * p; multiple <= n; multiple += p) isPrime[multiple] = false;
        }
        return isPrime;
    }

    public static List<int> PrimesUpTo(int n)
    {
        var isPrime = Eratosthenes(n);
        var primes = new List<int>();
        for (var i = 2; i <= n; i++)
            if (isPrime[i]) primes.Add(i);
        return primes;
    }

    public static LinearSieveResult Linear(int n)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        var spf = new int[n + 1];
        var primes = new List<int>();
        for (var i = 2; i <= n; i++)
        {
            if (spf[i] == 0)
            {
                spf[i] = i;
                primes.Add(i);
            }
            foreach (var p in primes)
            {
                if (p > spf[i] || (long)p * i > n) break;
                spf[p * i] = p;
            }
        }
        return new LinearSieveResult(spf, primes);
    }

    public static List<long> Segmented(long low, long high)
    {
        low = Math.Max(low, 2);
        if (low > high) return [];
        var root = (long)Math.Sqrt(high);
        while ((root + 1) * (root + 1) <= high) root++;
        while (root * root > high) root--;
        var composite = new bool[high - low + 1];
        foreach (var p in PrimesUpTo((int)root))
        {
            var start = Math.Max((long)p * p, (low + p - 1) / p * p);
            for (var multiple = start; multiple <= high; multiple += p) composite[multiple - low] = true;
        }
        var primes = new List<long>();
        for (var x = low; x <= high; x++)
            if (!composite[x - low]) primes.Add(x);
        return primes;
    }
}
