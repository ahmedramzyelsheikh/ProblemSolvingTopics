namespace ProblemSolving.Algorithms.NumberTheory;

public static class Totient
{
    public static long Phi(long n)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        var result = n;
        foreach (var (p, _) in Factorization.Factorize(n)) result -= result / p;
        return result;
    }

    public static int[] PhiUpTo(int n)
    {
        var phi = Enumerable.Range(0, Math.Max(n, 0) + 1).ToArray();
        for (var p = 2; p <= n; p++)
        {
            if (phi[p] != p) continue;
            for (var multiple = p; multiple <= n; multiple += p) phi[multiple] -= phi[multiple] / p;
        }
        return phi;
    }

    public static long GcdSum(long n) => Factorization.Divisors(n).Sum(d => d * Phi(n / d));
}
