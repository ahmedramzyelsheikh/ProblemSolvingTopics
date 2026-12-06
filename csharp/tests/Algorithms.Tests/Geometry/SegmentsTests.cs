using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class SegmentsTests
{
    private static bool ParametricIntersect(Point a, Point b, Point c, Point d)
    {
        Point r = b - a, s = d - c;
        var denominator = Vectors.Cross(r, s);
        var tNumerator = Vectors.Cross(c - a, s);
        var uNumerator = Vectors.Cross(c - a, r);
        if (denominator != 0)
        {
            bool Inside(long numerator) => denominator > 0 ? numerator >= 0 && numerator <= denominator : numerator <= 0 && numerator >= denominator;
            return Inside(tNumerator) && Inside(uNumerator);
        }
        if (uNumerator != 0 || Vectors.Cross(c - a, s) != 0) return false;
        if (r == default && s == default) return a == c;
        var axis = r == default ? s : r;
        long lo1 = Vectors.Dot(a, axis), hi1 = Vectors.Dot(b, axis), lo2 = Vectors.Dot(c, axis), hi2 = Vectors.Dot(d, axis);
        if (lo1 > hi1) (lo1, hi1) = (hi1, lo1);
        if (lo2 > hi2) (lo2, hi2) = (hi2, lo2);
        return Math.Max(lo1, lo2) <= Math.Min(hi1, hi2);
    }

    internal static Point RandomPoint(Random random, int range) => new(random.Next(-range, range + 1), random.Next(-range, range + 1));

    [Fact]
    public void Examples()
    {
        Assert.True(Segments.Intersect(new(0, 0), new(4, 4), new(0, 4), new(4, 0)));
        Assert.True(Segments.Intersect(new(0, 0), new(2, 2), new(2, 2), new(3, 0)));
        Assert.False(Segments.Intersect(new(0, 0), new(1, 1), new(2, 2), new(3, 3)));
        var p = Segments.IntersectionPoint(new(0, 0), new(4, 4), new(0, 4), new(4, 0));
        Assert.NotNull(p);
        Assert.Equal(2.0, p.Value.X, 9);
        Assert.Equal(2.0, p.Value.Y, 9);
        var overlap = Segments.CollinearOverlap(new(0, 0), new(4, 4), new(6, 6), new(2, 2));
        Assert.Equal((new Point(2, 2), new Point(4, 4)), overlap);
        Assert.Equal(Math.Sqrt(10), Segments.DistanceToSegment(new(5, 3), new(0, 0), new(4, 0)), 9);
    }

    [Fact]
    public void AgreesWithAParametricSolution()
    {
        var random = new Random(12101);
        for (var iteration = 0; iteration < 50000; iteration++)
        {
            var range = iteration % 2 == 0 ? 3 : 1000;
            Point a = RandomPoint(random, range), b = RandomPoint(random, range), c = RandomPoint(random, range), d = RandomPoint(random, range);
            var expected = ParametricIntersect(a, b, c, d);
            Assert.Equal(expected, Segments.Intersect(a, b, c, d));
            var p = Segments.IntersectionPoint(a, b, c, d);
            Assert.Equal(expected && Vectors.Cross(b - a, d - c) != 0, p.HasValue);
            var overlap = Segments.CollinearOverlap(a, b, c, d);
            if (overlap is { } o)
            {
                Assert.True(expected);
                Assert.True(Segments.OnSegment(o.From, a, b));
                Assert.True(Segments.OnSegment(o.To, c, d));
            }
        }
    }

    [Fact]
    public void DistanceMatchesSampling()
    {
        var random = new Random(12102);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            Point a = RandomPoint(random, 20), b = RandomPoint(random, 20), c = RandomPoint(random, 20), d = RandomPoint(random, 20);
            var sampled = double.MaxValue;
            for (var i = 0; i <= 200; i++)
            {
                var t = i / 200.0;
                double x = a.X + t * (b.X - a.X), y = a.Y + t * (b.Y - a.Y);
                for (var j = 0; j <= 200; j++)
                {
                    var u = j / 200.0;
                    sampled = Math.Min(sampled, Math.Sqrt(Math.Pow(x - (c.X + u * (d.X - c.X)), 2) + Math.Pow(y - (c.Y + u * (d.Y - c.Y)), 2)));
                }
            }
            var exact = Segments.Distance(a, b, c, d);
            Assert.True(exact <= sampled + 1e-9);
            Assert.True(sampled - exact < 0.3);
        }
    }
}
