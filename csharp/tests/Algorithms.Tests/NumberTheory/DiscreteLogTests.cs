using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class DiscreteLogTests
{
    [Fact]
    public void BabyStepGiantStepFindsTheSmallestExponent()
    {
        Assert.Equal(0, DiscreteLog.Solve(2, 1, 5));
        Assert.Equal(3, DiscreteLog.Solve(2, 3, 5));
        Assert.Equal(4, DiscreteLog.Solve(3, 13, 17));
        Assert.Null(DiscreteLog.Solve(4, 3, 7));
        Assert.Equal(0, DiscreteLog.Solve(5, 0, 1));
        Assert.Equal(3, DiscreteLog.Solve(2, 0, 8));
        Assert.Equal(0, DiscreteLog.Solve(6, 1, 9));
        Assert.Null(DiscreteLog.Solve(6, 2, 9));
        const long p = 1_000_000_007;
        var target = ModularArithmetic.ModPow(5, 123_456_789, p);
        var found = DiscreteLog.Solve(5, target, p);
        Assert.NotNull(found);
        Assert.Equal(target, ModularArithmetic.ModPow(5, found.Value, p));
        for (long m = 1; m <= 60; m++)
            for (long a = 0; a < m; a++)
                for (long b = 0; b < m; b++)
                {
                    long? expected = null;
                    var value = 1 % m;
                    for (long e = 0; e <= 2 * m; e++)
                    {
                        if (value == b)
                        {
                            expected = e;
                            break;
                        }
                        value = value * a % m;
                    }
                    Assert.Equal(expected, DiscreteLog.Solve(a, b, m));
                }
    }
}
