using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Mathematics;

public static class Probability
{
    public static long FractionMod(long numerator, long denominator, long p)
    {
        numerator = (numerator % p + p) % p;
        return numerator * ModularArithmetic.ModInversePrime((denominator % p + p) % p, p) % p;
    }

    public static double CouponCollectorExpected(int n)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        double harmonic = 0;
        for (var k = 1; k <= n; k++) harmonic += 1.0 / k;
        return n * harmonic;
    }

    public static long CouponCollectorMod(int n, long p)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(n, 1);
        long harmonic = 0;
        for (var k = 1; k <= n; k++) harmonic = (harmonic + ModularArithmetic.ModInversePrime(k, p)) % p;
        return harmonic * (n % p) % p;
    }

    public static double ExpectedMaximumOfDice(int faces, int dice)
    {
        ArgumentOutOfRangeException.ThrowIfLessThan(faces, 1);
        ArgumentOutOfRangeException.ThrowIfLessThan(dice, 1);
        double expected = 0;
        for (var m = 1; m <= faces; m++)
            expected += m * (Math.Pow((double)m / faces, dice) - Math.Pow((double)(m - 1) / faces, dice));
        return expected;
    }

    public static double ExpectedInversions(int n)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(n);
        return (double)n * (n - 1) / 4.0;
    }
}
