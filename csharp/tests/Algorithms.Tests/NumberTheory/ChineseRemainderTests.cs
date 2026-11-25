using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class ChineseRemainderTests
{
    [Fact]
    public void ChineseRemainderTheorem()
    {
        Assert.Equal(new Congruence(23, 105), ChineseRemainder.Solve([new(2, 3), new(3, 5), new(2, 7)]));
        Assert.Null(ChineseRemainder.Solve([new(1, 4), new(2, 6)]));
        Assert.Equal(new Congruence(11, 12), ChineseRemainder.Solve([new(3, 4), new(5, 6)]));
        Assert.Equal(new Congruence(0, 1), ChineseRemainder.Solve([]));
        var big = ChineseRemainder.Solve([new(1, 1_000_000_007L), new(2, 998_244_353L)]);
        Assert.NotNull(big);
        Assert.Equal(1, big.Value.Remainder % 1_000_000_007L);
        Assert.Equal(2, big.Value.Remainder % 998_244_353L);
        var random = new Random(124);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var system = Enumerable.Range(0, random.Next(1, 4)).Select(_ => new Congruence(random.Next(-10, 20), random.Next(1, 13))).ToList();
            var product = system.Aggregate(1L, (p, c) => p * c.Modulus);
            long first = -1;
            for (long x = 0; x < product && first < 0; x++)
                if (system.All(c => ((x - c.Remainder) % c.Modulus + c.Modulus) % c.Modulus == 0)) first = x;
            var result = ChineseRemainder.Solve(system);
            Assert.Equal(first >= 0, result.HasValue);
            if (result is { } r)
            {
                Assert.Equal(first, r.Remainder);
                Assert.Equal(system.Aggregate(1L, (l, c) => Gcd.Lcm(l, c.Modulus)), r.Modulus);
            }
        }
    }
}
