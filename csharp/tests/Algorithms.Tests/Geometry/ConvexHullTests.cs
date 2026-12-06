using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

public class ConvexHullTests
{
    private static bool CoveredByOthers(IReadOnlyList<Point> points, int index)
    {
        var p = points[index];
        var n = points.Count;
        for (var i = 0; i < n; i++)
        {
            if (i == index) continue;
            for (var j = i + 1; j < n; j++)
            {
                if (j == index) continue;
                if (Segments.OnSegment(p, points[i], points[j])) return true;
                for (var k = j + 1; k < n; k++)
                {
                    if (k == index || Vectors.Cross(points[i], points[j], points[k]) == 0) continue;
                    long a = Vectors.Cross(points[i], points[j], p), b = Vectors.Cross(points[j], points[k], p), c = Vectors.Cross(points[k], points[i], p);
                    if ((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0)) return true;
                }
            }
        }
        return false;
    }

    private static bool OnHullBoundary(IReadOnlyList<Point> points, int index)
    {
        if (points.Count == 1) return true;
        for (var q = 0; q < points.Count; q++)
        {
            if (q == index) continue;
            var sides = points.Select(r => Math.Sign(Vectors.Cross(points[index], points[q], r))).ToList();
            if (sides.All(s => s >= 0) || sides.All(s => s <= 0)) return true;
        }
        return false;
    }

    [Fact]
    public void SmallSetWithAndWithoutCollinearPoints()
    {
        List<Point> points = [new(0, 0), new(2, 0), new(4, 0), new(4, 4), new(0, 4), new(2, 2), new(1, 3), new(0, 2)];
        Assert.Equal([new(0, 0), new(4, 0), new(4, 4), new(0, 4)], ConvexHull.Build(points));
        Assert.Equal([new(0, 0), new(2, 0), new(4, 0), new(4, 4), new(0, 4), new(0, 2)], ConvexHull.Build(points, true));
        Assert.Equal([new(1, 1), new(3, 3)], ConvexHull.Build([new(1, 1), new(2, 2), new(3, 3)]));
    }

    [Fact]
    public void CornersAndBoundaryMatchBruteForce()
    {
        var random = new Random(12401);
        for (var iteration = 0; iteration < 500; iteration++)
        {
            var range = 1 + random.Next(5);
            var points = Enumerable.Range(0, 1 + random.Next(10)).Select(_ => SegmentsTests.RandomPoint(random, range)).Distinct().ToList();
            var corners = Enumerable.Range(0, points.Count).Where(i => !CoveredByOthers(points, i)).Select(i => points[i]).ToHashSet();
            var boundary = Enumerable.Range(0, points.Count).Where(i => OnHullBoundary(points, i)).Select(i => points[i]).ToHashSet();
            var strict = ConvexHull.Build(points);
            var full = ConvexHull.Build(points, true);
            Assert.True(corners.SetEquals(strict) && strict.Count == corners.Count);
            Assert.True(boundary.SetEquals(full) && full.Count == boundary.Count);
            if (strict.Count < 3) continue;
            for (var i = 0; i < strict.Count; i++) Assert.True(Vectors.Cross(strict[i], strict[(i + 1) % strict.Count], strict[(i + 2) % strict.Count]) > 0);
            for (var i = 0; i < full.Count; i++) Assert.True(Vectors.Cross(full[i], full[(i + 1) % full.Count], full[(i + 2) % full.Count]) >= 0);
        }
    }
}
