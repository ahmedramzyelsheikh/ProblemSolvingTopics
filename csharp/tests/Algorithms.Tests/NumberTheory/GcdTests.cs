using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class GcdTests
{
    private static long Reference(long a, long b) => b == 0 ? Math.Abs(a) : Reference(b, a % b);

    [Fact]
    public void GcdAndLcm()
    {
        Assert.Equal(6, Gcd.Of(12, 18));
        Assert.Equal(6, Gcd.Of(-12, 18));
        Assert.Equal(7, Gcd.Of(0, 7));
        Assert.Equal(0, Gcd.Of(0, 0));
        Assert.Equal(12, Gcd.Lcm(4, 6));
        Assert.Equal(0, Gcd.Lcm(0, 5));
        Assert.Equal(1_000_000_007L * 998_244_353L, Gcd.Lcm(1_000_000_007L, 998_244_353L));
        Assert.Throws<OverflowException>(() => Gcd.Lcm(4_000_000_000_000_000_000L, 3));
        var random = new Random(121);
        for (var iteration = 0; iteration < 2000; iteration++)
        {
            long a = random.Next(-1_000_000, 1_000_001), b = random.Next(-1_000_000, 1_000_001);
            Assert.Equal(Reference(a, b), Gcd.Of(a, b));
        }
    }

    [Fact]
    public void ExtendedEuclidGivesBezoutCoefficients()
    {
        var random = new Random(122);
        for (var iteration = 0; iteration < 2000; iteration++)
        {
            long a = random.Next(-1000, 1001), b = random.Next(-1000, 1001);
            var (g, x, y) = Gcd.Extended(a, b);
            Assert.Equal(Reference(a, b), g);
            Assert.Equal(g, a * x + b * y);
        }
    }

    [Fact]
    public void LinearDiophantineEquations()
    {
        var solution = Gcd.SolveLinearDiophantine(6, 9, 15);
        Assert.NotNull(solution);
        Assert.Equal(15, 6 * solution.Value.X + 9 * solution.Value.Y);
        Assert.Null(Gcd.SolveLinearDiophantine(6, 9, 10));
        Assert.Null(Gcd.SolveLinearDiophantine(0, 0, 3));
        var random = new Random(123);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            long a = random.Next(-20, 21), b = random.Next(-20, 21), c = random.Next(-100, 101);
            var exists = false;
            for (long x = -200; x <= 200 && !exists; x++)
                for (long y = -200; y <= 200 && !exists; y++)
                    exists = a * x + b * y == c;
            var result = Gcd.SolveLinearDiophantine(a, b, c);
            Assert.Equal(exists, result.HasValue);
            if (result is { } s)
                for (long t = -3; t <= 3; t++)
                    Assert.Equal(c, a * (s.X + t * s.StepX) + b * (s.Y + t * s.StepY));
        }
    }
}
