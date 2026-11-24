using ProblemSolving.Algorithms.CoreTechniques;

namespace ProblemSolving.Algorithms.Tests.CoreTechniques;

public class TernarySearchTests
{
    [Fact]
    public void IntegerTernarySearchOnAParabola()
    {
        static long F(long x) => (x - 37) * (x - 37) + 5;
        Assert.Equal(37, TernarySearch.MinInt(-1000, 1000, F));
        Assert.Equal(37, TernarySearch.MinIntThirds(-1000, 1000, F));
        Assert.Equal(37, TernarySearch.MinInt(37, 37, F));
        Assert.Equal(40, TernarySearch.MinInt(40, 90, F));
        Assert.Equal(10, TernarySearch.MinInt(-90, 10, F));
    }

    [Fact]
    public void IntegerTernarySearchReturnsTheFirstPointOfAFlatMinimum()
    {
        static long F(long x) => Math.Max(Math.Abs(x - 10), 3);
        Assert.Equal(7, TernarySearch.MinInt(-100, 100, F));
        Assert.Equal(3, F(TernarySearch.MinIntThirds(-100, 100, F)));
    }

    [Fact]
    public void IntegerTernarySearchMatchesBruteForceOnSumsOfDistances()
    {
        var random = new Random(17);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var points = new long[random.Next(1, 9)];
            for (var i = 0; i < points.Length; i++) points[i] = random.Next(-20, 21);
            long F(long x) => points.Sum(p => Math.Abs(p - x));
            var best = Enumerable.Range(-25, 51).Min(x => F(x));
            Assert.Equal(best, F(TernarySearch.MinInt(-25, 25, F)));
            Assert.Equal(best, F(TernarySearch.MinIntThirds(-25, 25, F)));
        }
    }

    [Fact]
    public void RealTernarySearchAndGoldenSection()
    {
        static double F(double x) => (x - Math.PI) * (x - Math.PI) + 1;
        Assert.True(Math.Abs(TernarySearch.MinReal(-10, 10, F) - Math.PI) < 1e-6);
        Assert.True(Math.Abs(TernarySearch.GoldenSectionMin(-10, 10, F) - Math.PI) < 1e-6);
        static double G(double x) => Math.Abs(x + 2.5) + Math.Abs(x - 1.5);
        Assert.Equal(4.0, G(TernarySearch.MinReal(-100, 100, G)), 1e-9);
        static double H(double x) => Math.Exp(x) - 2 * x;
        Assert.True(Math.Abs(TernarySearch.GoldenSectionMin(-5, 5, H) - Math.Log(2)) < 1e-6);
    }
}
