using ProblemSolving.Algorithms.NumberTheory;

namespace ProblemSolving.Algorithms.Tests.NumberTheory;

public class InclusionExclusionTests
{
    [Fact]
    public void CountDivisibleByAny()
    {
        Assert.Equal(12, InclusionExclusion.CountDivisibleByAny(20, [2, 5]));
        Assert.Equal(0, InclusionExclusion.CountDivisibleByAny(20, []));
        var random = new Random(141);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            long n = random.Next(500);
            var ds = Enumerable.Range(0, random.Next(6)).Select(_ => (long)random.Next(1, 31)).ToArray();
            long expected = 0;
            for (long x = 1; x <= n; x++)
                if (ds.Any(d => x % d == 0)) expected++;
            Assert.Equal(expected, InclusionExclusion.CountDivisibleByAny(n, ds));
        }
    }

    [Fact]
    public void CountCoprimeUpTo()
    {
        Assert.Equal(12, InclusionExclusion.CountCoprimeUpTo(36, 36));
        Assert.Equal(0, InclusionExclusion.CountCoprimeUpTo(0, 5));
        for (long x = 1; x <= 80; x++)
            for (long n = 0; n <= 120; n += 7)
            {
                long expected = 0;
                for (long k = 1; k <= n; k++)
                    if (Gcd.Of(k, x) == 1) expected++;
                Assert.Equal(expected, InclusionExclusion.CountCoprimeUpTo(n, x));
            }
    }

    [Fact]
    public void Derangements()
    {
        long[] known = [1, 0, 1, 2, 9, 44, 265, 1854, 14833, 133496];
        for (var n = 0; n < known.Length; n++) Assert.Equal(known[n], InclusionExclusion.Derangements(n));
        for (var n = 2; n <= 20; n++)
            Assert.Equal((n - 1) * (InclusionExclusion.Derangements(n - 1) + InclusionExclusion.Derangements(n - 2)), InclusionExclusion.Derangements(n));
    }
}
