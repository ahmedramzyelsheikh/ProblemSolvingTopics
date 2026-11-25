namespace ProblemSolving.Algorithms.NumberTheory;

public readonly record struct ExtendedGcdResult(long G, long X, long Y);

public readonly record struct DiophantineSolution(long X, long Y, long StepX, long StepY);

public static class Gcd
{
    public static long Of(long a, long b)
    {
        a = Math.Abs(a);
        b = Math.Abs(b);
        while (b != 0) (a, b) = (b, a % b);
        return a;
    }

    public static long Lcm(long a, long b)
    {
        if (a == 0 || b == 0) return 0;
        var result = (Int128)(Math.Abs(a) / Of(a, b)) * Math.Abs(b);
        if (result > long.MaxValue) throw new OverflowException("lcm does not fit in 64 bits.");
        return (long)result;
    }

    public static ExtendedGcdResult Extended(long a, long b)
    {
        long oldR = a, r = b, oldX = 1, x = 0, oldY = 0, y = 1;
        while (r != 0)
        {
            var q = oldR / r;
            (oldR, r) = (r, oldR - q * r);
            (oldX, x) = (x, oldX - q * x);
            (oldY, y) = (y, oldY - q * y);
        }
        return oldR < 0 ? new ExtendedGcdResult(-oldR, -oldX, -oldY) : new ExtendedGcdResult(oldR, oldX, oldY);
    }

    public static DiophantineSolution? SolveLinearDiophantine(long a, long b, long c)
    {
        if (a == 0 && b == 0) return c == 0 ? new DiophantineSolution(0, 0, 0, 0) : null;
        var (g, x0, y0) = Extended(a, b);
        if (c % g != 0) return null;
        var k = c / g;
        return new DiophantineSolution((long)((Int128)x0 * k), (long)((Int128)y0 * k), b / g, -(a / g));
    }
}
