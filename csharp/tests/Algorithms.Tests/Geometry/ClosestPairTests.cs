using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class ClosestPairTests
{
    [Fact]
    public void SmallSet()
    {
        var (d2, a, b) = ClosestPair.Find([new(0, 0), new(10, 10), new(3, 4), new(7, 7), new(20, 0)]);
        Assert.Equal(18, d2);
        Assert.Equal(18, Vectors.Norm2(b - a));
        Assert.Equal(0, ClosestPair.Find([new(5, 5), new(1, 2), new(5, 5)]).Distance2);
    }

    [Fact]
    public void MatchesAllPairs()
    {
        var random = new Random(12601);
        for (var iteration = 0; iteration < 400; iteration++)
        {
            var range = iteration % 3 == 0 ? 5L : iteration % 3 == 1 ? 1000L : 1_000_000_000L;
            var points = Enumerable.Range(0, 2 + random.Next(200))
                .Select(_ => new Point(random.NextInt64(-range, range + 1), random.NextInt64(-range, range + 1))).ToList();
            var best = long.MaxValue;
            for (var i = 0; i < points.Count; i++)
            {
                for (var j = i + 1; j < points.Count; j++) best = Math.Min(best, Vectors.Norm2(points[j] - points[i]));
            }
            var (d2, a, b) = ClosestPair.Find(points);
            Assert.Equal(best, d2);
            Assert.Equal(best, Vectors.Norm2(b - a));
        }
    }
}
