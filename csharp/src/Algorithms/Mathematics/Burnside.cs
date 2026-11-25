using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Mathematics;

public static class Burnside
{
    public static long CountNecklaces(long n, long colors, long p)
    {
        if (n < 1 || colors < 0) throw new ArgumentOutOfRangeException(nameof(n), "Need n >= 1 and colors >= 0.");
        long total = 0;
        foreach (var d in Factorization.Divisors(n))
            total = (total + Totient.Phi(d) % p * ModularArithmetic.ModPow(colors, n / d, p)) % p;
        return total * ModularArithmetic.ModInversePrime(n % p, p) % p;
    }

    public static long CountBracelets(long n, long colors, long p)
    {
        if (n < 1 || colors < 0) throw new ArgumentOutOfRangeException(nameof(n), "Need n >= 1 and colors >= 0.");
        var rotations = CountNecklaces(n, colors, p) * (n % p) % p;
        long reflections;
        if (n % 2 == 1)
        {
            reflections = n % p * ModularArithmetic.ModPow(colors, (n + 1) / 2, p) % p;
        }
        else
        {
            var half = n / 2 % p;
            reflections = (half * ModularArithmetic.ModPow(colors, n / 2, p) + half * ModularArithmetic.ModPow(colors, n / 2 + 1, p)) % p;
        }
        return (rotations + reflections) % p * ModularArithmetic.ModInversePrime(2 * n % p, p) % p;
    }
}
