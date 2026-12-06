using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class RotatingCalipersTests
{
    [Fact]
    public void Rectangle()
    {
        List<Point> rectangle = [new(0, 0), new(6, 0), new(6, 2), new(0, 2), new(3, 1)];
        var (d2, a, b) = RotatingCalipers.FarthestPair(rectangle);
        Assert.Equal(40, d2);
        Assert.Equal(40, Vectors.Norm2(b - a));
        Assert.Equal(2.0, RotatingCalipers.Width(rectangle), 9);
        Assert.Equal(0.0, RotatingCalipers.Width([new(0, 0), new(5, 5)]));
    }

    [Fact]
    public void MatchBruteForce()
    {
        var random = new Random(12501);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var range = 1 + random.Next(iteration % 2 == 1 ? 1000 : 6);
            var points = Enumerable.Range(0, 1 + random.Next(30)).Select(_ => SegmentsTests.RandomPoint(random, range)).ToList();
            var best = points.SelectMany(p => points.Select(q => Vectors.Norm2(q - p))).Max();
            var (d2, a, b) = RotatingCalipers.FarthestPair(points);
            Assert.Equal(best, d2);
            Assert.Equal(best, Vectors.Norm2(b - a));
            var hull = ConvexHull.Build(points);
            double expected = 0;
            if (hull.Count >= 3)
            {
                expected = Enumerable.Range(0, hull.Count)
                    .Min(i => points.Max(p => Vectors.DistanceToLine(p, hull[i], hull[(i + 1) % hull.Count])));
            }
            Assert.Equal(expected, RotatingCalipers.Width(points), 1e-9 * Math.Max(1, expected));
        }
    }
}
