using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class PointTests
{
    [Fact]
    public void CrossDotAndOrientation()
    {
        Point a = new(1, 2), b = new(3, -1);
        Assert.Equal(1, Vectors.Dot(a, b));
        Assert.Equal(-7, Vectors.Cross(a, b));
        Assert.Equal(1, Vectors.Orientation(new(0, 0), new(4, 0), new(1, 3)));
        Assert.Equal(-1, Vectors.Orientation(new(0, 0), new(4, 0), new(1, -3)));
        Assert.Equal(0, Vectors.Orientation(new(0, 0), new(4, 4), new(-2, -2)));
        Assert.Equal(5.0, Vectors.DistanceToLine(new(0, 5), new(-3, 0), new(7, 0)), 9);
    }

    [Fact]
    public void OrientationAgreesWithFloatingPointArea()
    {
        var random = new Random(12001);
        for (var iteration = 0; iteration < 20000; iteration++)
        {
            Point Next() => new(random.Next(-1000, 1001), random.Next(-1000, 1001));
            Point a = Next(), b = Next(), c = Next();
            var area = ((double)b.X - a.X) * ((double)c.Y - a.Y) - ((double)b.Y - a.Y) * ((double)c.X - a.X);
            Assert.Equal(Math.Sign(area), Vectors.Orientation(a, b, c));
            Assert.Equal(-Vectors.Orientation(a, c, b), Vectors.Orientation(a, b, c));
        }
    }

    [Fact]
    public void SortingByArgumentMatchesAtan2()
    {
        var random = new Random(12002);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var points = Enumerable.Range(0, 1 + random.Next(40)).Select(_ => new Point(random.Next(-4, 5), random.Next(-4, 5))).ToList();
            Vectors.SortByArgument(points);
            static double Argument(Point p) => p.X == 0 && p.Y == 0 ? 0 : Math.Atan2(p.Y, p.X);
            for (var i = 0; i + 1 < points.Count; i++) Assert.True(Argument(points[i]) <= Argument(points[i + 1]) + 1e-12);
        }
    }
}
