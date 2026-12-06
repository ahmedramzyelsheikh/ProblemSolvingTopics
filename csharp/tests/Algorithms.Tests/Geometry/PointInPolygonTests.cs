using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class PointInPolygonTests
{
    /// <summary>A random strictly convex polygon: edge vectors summing to zero, sorted by angle, parallel ones merged.</summary>
    internal static List<Point> RandomConvexPolygon(Random random, int range, int edges)
    {
        while (true)
        {
            var vectors = Enumerable.Range(0, edges).Select(_ => SegmentsTests.RandomPoint(random, range)).Where(v => v != default).ToList();
            var sum = vectors.Aggregate(default(Point), (s, v) => s + v);
            if (sum != default) vectors.Add(default(Point) - sum);
            Vectors.SortByArgument(vectors);
            var merged = new List<Point>();
            foreach (var v in vectors)
            {
                if (merged.Count > 0 && Vectors.Cross(merged[^1], v) == 0 && Vectors.Dot(merged[^1], v) > 0) merged[^1] += v;
                else merged.Add(v);
            }
            if (merged.Count >= 2 && Vectors.Cross(merged[^1], merged[0]) == 0 && Vectors.Dot(merged[^1], merged[0]) > 0)
            {
                merged[0] += merged[^1];
                merged.RemoveAt(merged.Count - 1);
            }
            if (merged.Count < 3) continue;
            var polygon = new List<Point> { default };
            for (var i = 0; i + 1 < merged.Count; i++) polygon.Add(polygon[^1] + merged[i]);
            return polygon;
        }
    }

    private static Location Reference(IReadOnlyList<Point> polygon, Point p)
    {
        double total = 0;
        for (var i = 0; i < polygon.Count; i++)
        {
            if (Segments.OnSegment(p, polygon[i], polygon[(i + 1) % polygon.Count])) return Location.Boundary;
            Point a = polygon[i] - p, b = polygon[(i + 1) % polygon.Count] - p;
            total += Math.Atan2(Vectors.Cross(a, b), Vectors.Dot(a, b));
        }
        return Math.Abs(total) > 3.0 ? Location.Inside : Location.Outside;
    }

    [Fact]
    public void ConcaveExample()
    {
        List<Point> polygon = [new(0, 0), new(6, 0), new(6, 6), new(3, 2), new(0, 6)];
        Assert.Equal(Location.Inside, PointInPolygon.Locate(polygon, new(1, 1)));
        Assert.Equal(Location.Outside, PointInPolygon.Locate(polygon, new(3, 4)));
        Assert.Equal(Location.Boundary, PointInPolygon.Locate(polygon, new(3, 0)));
        Assert.Equal(Location.Boundary, PointInPolygon.Locate(polygon, new(3, 2)));
        Assert.Equal(1, PointInPolygon.WindingNumber(polygon, new(1, 1)));
    }

    [Fact]
    public void RayCastingAndWindingAgreeWithTheSweptAngle()
    {
        var random = new Random(12301);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var range = 3 + random.Next(10);
            var polygon = GeometryTestHelpers.RandomStarPolygon(random, range, 3 + random.Next(12));
            for (var x = -range - 1; x <= range + 1; x++)
            {
                for (var y = -range - 1; y <= range + 1; y++)
                {
                    var expected = Reference(polygon, new(x, y));
                    Assert.Equal(expected, PointInPolygon.Locate(polygon, new(x, y)));
                    if (expected != Location.Boundary) Assert.Equal(expected == Location.Inside ? 1 : 0, PointInPolygon.WindingNumber(polygon, new(x, y)));
                }
            }
        }
    }

    [Fact]
    public void ConvexLocatorAgreesWithRayCasting()
    {
        var random = new Random(12302);
        for (var iteration = 0; iteration < 300; iteration++)
        {
            var polygon = RandomConvexPolygon(random, 6, 3 + random.Next(10));
            var locator = new ConvexPolygonLocator(polygon);
            for (var x = polygon.Min(p => p.X) - 1; x <= polygon.Max(p => p.X) + 1; x++)
            {
                for (var y = polygon.Min(p => p.Y) - 1; y <= polygon.Max(p => p.Y) + 1; y++)
                {
                    Assert.Equal(PointInPolygon.Locate(polygon, new(x, y)), locator.Locate(new(x, y)));
                }
            }
        }
    }
}
