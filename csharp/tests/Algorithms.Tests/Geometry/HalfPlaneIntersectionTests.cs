using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class HalfPlaneIntersectionTests
{
    private static List<PointD> Clip(List<PointD> polygon, HalfPlane h)
    {
        var result = new List<PointD>();
        bool Inside(PointD r) => PointD.Cross(h.D, r - h.P) >= 0;
        for (var i = 0; i < polygon.Count; i++)
        {
            PointD a = polygon[i], b = polygon[(i + 1) % polygon.Count];
            if (Inside(a)) result.Add(a);
            if (Inside(a) == Inside(b)) continue;
            var t = PointD.Cross(h.D, h.P - a) / PointD.Cross(h.D, b - a);
            result.Add(a + (b - a) * t);
        }
        return result;
    }

    [Fact]
    public void FewConstraints()
    {
        List<HalfPlane> triangle = [new(new(0, 0), new(0, -1)), new(new(0, 0), new(1, 0)), new(new(4, 0), new(-1, 1))];
        Assert.Equal(8.0, HalfPlaneIntersection.Area(HalfPlaneIntersection.Solve(triangle)), 6);
        Assert.Equal(20.0, HalfPlaneIntersection.Area(HalfPlaneIntersection.Solve([new(new(0, 0), new(1, 0)), new(new(0, 1), new(-1, 0))], 10)), 6);
        Assert.Empty(HalfPlaneIntersection.Solve([new(new(1, 0), new(0, -1)), new(new(0, 0), new(0, 1))], 10));
    }

    [Fact]
    public void MatchesClippingTheBoundingBox()
    {
        var random = new Random(12701);
        const double bound = 100;
        for (var iteration = 0; iteration < 1000; iteration++)
        {
            var planes = new List<HalfPlane>();
            for (var i = 1 + random.Next(12); i > 0; i--)
            {
                var d = new PointD(random.Next(-20, 21), random.Next(-20, 21));
                if (d == default) d = new PointD(1, 0);
                planes.Add(new HalfPlane(new PointD(random.Next(-20, 21), random.Next(-20, 21)), d));
            }
            List<PointD> reference = [new(-bound, -bound), new(bound, -bound), new(bound, bound), new(-bound, bound)];
            foreach (var h in planes) reference = Clip(reference, h);
            var expected = reference.Count >= 3 ? HalfPlaneIntersection.Area(reference) : 0;
            var result = HalfPlaneIntersection.Solve(planes, bound);
            var actual = result.Count >= 3 ? HalfPlaneIntersection.Area(result) : 0;
            Assert.True(Math.Abs(actual - expected) <= 1e-6 * Math.Max(1, expected), $"{actual} vs {expected}");
        }
    }
}
