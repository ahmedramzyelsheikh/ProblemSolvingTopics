using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class CirclesTests
{
    private static double Distance(PointD a, PointD b) => Math.Sqrt(PointD.Dot(a - b, a - b));

    private static double DistanceToLine(PointD p, PointD a, PointD b) => Math.Abs(PointD.Cross(b - a, p - a)) / Distance(a, b);

    private static PointD RandomPoint(Random random, int range) => new(random.Next(-range, range + 1), random.Next(-range, range + 1));

    [Fact]
    public void ExactExamples()
    {
        var circle = new Circle(new(0, 0), 5);
        Assert.Equal(2, Circles.LineIntersection(circle, new(-10, 3), new(10, 3)).Count);
        Assert.Single(Circles.LineIntersection(circle, new(-10, 5), new(10, 5)));
        Assert.Empty(Circles.LineIntersection(circle, new(-10, 6), new(10, 6)));
        var points = Circles.CircleIntersection(circle, new Circle(new(8, 0), 5));
        Assert.Equal(2, points.Count);
        Assert.Equal(4.0, points[0].X, 9);
        Assert.Equal(3.0, Math.Abs(points[0].Y), 9);
        Assert.Single(Circles.CircleIntersection(circle, new Circle(new(10, 0), 5)));
        Assert.Empty(Circles.CircleIntersection(circle, new Circle(new(11, 0), 5)));
        var c = Circles.Circumcircle(new(0, 0), new(4, 0), new(0, 3));
        Assert.NotNull(c);
        Assert.Equal(2.5, c.Value.R, 9);
        Assert.Null(Circles.Circumcircle(new(0, 0), new(1, 1), new(2, 2)));
    }

    [Fact]
    public void RandomIntersectionsLieOnBothCurves()
    {
        var random = new Random(12801);
        for (var iteration = 0; iteration < 2000; iteration++)
        {
            var a = new Circle(RandomPoint(random, 10), 1 + random.Next(8));
            var p = RandomPoint(random, 10);
            var q = RandomPoint(random, 10);
            if (p == q) q = new PointD(q.X + 1, q.Y);
            var d = DistanceToLine(a.C, p, q);
            var linePoints = Circles.LineIntersection(a, p, q);
            if (d < a.R - 1e-6) Assert.Equal(2, linePoints.Count);
            if (d > a.R + 1e-6) Assert.Empty(linePoints);
            foreach (var x in linePoints)
            {
                Assert.Equal(a.R, Distance(x, a.C), 1e-6);
                Assert.True(DistanceToLine(x, p, q) < 1e-6);
            }
            var b = new Circle(RandomPoint(random, 10), 1 + random.Next(8));
            var centres = Distance(a.C, b.C);
            var circlePoints = Circles.CircleIntersection(a, b);
            if (centres > 1e-9 && centres < a.R + b.R - 1e-6 && centres > Math.Abs(a.R - b.R) + 1e-6) Assert.Equal(2, circlePoints.Count);
            if (centres > a.R + b.R + 1e-6 || centres < Math.Abs(a.R - b.R) - 1e-6) Assert.Empty(circlePoints);
            foreach (var x in circlePoints)
            {
                Assert.Equal(a.R, Distance(x, a.C), 1e-6);
                Assert.Equal(b.R, Distance(x, b.C), 1e-6);
            }
        }
    }

    [Fact]
    public void MinimumEnclosingCircleMatchesPairsAndTriples()
    {
        var random = new Random(12802);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var points = Enumerable.Range(0, 1 + random.Next(12)).Select(_ => RandomPoint(random, iteration % 2 == 1 ? 1000 : 5)).ToList();
            var best = double.MaxValue;
            void Try(Circle c)
            {
                if (points.All(p => c.Contains(p, 1e-6))) best = Math.Min(best, c.R);
            }
            for (var i = 0; i < points.Count; i++)
            {
                for (var j = i + 1; j < points.Count; j++)
                {
                    Try(new Circle(new((points[i].X + points[j].X) / 2, (points[i].Y + points[j].Y) / 2), Distance(points[i], points[j]) / 2));
                    for (var k = j + 1; k < points.Count; k++)
                    {
                        if (Circles.Circumcircle(points[i], points[j], points[k]) is { } c) Try(c);
                    }
                }
            }
            if (best == double.MaxValue) best = 0;
            var mec = Circles.MinimumEnclosingCircle(points);
            Assert.Equal(best, mec.R, 1e-9 * Math.Max(1, best));
            Assert.All(points, p => Assert.True(mec.Contains(p, 1e-6)));
        }
    }
}
