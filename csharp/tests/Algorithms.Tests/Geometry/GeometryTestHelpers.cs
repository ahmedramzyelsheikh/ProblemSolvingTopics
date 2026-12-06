using ProblemSolving.Algorithms.Geometry;

namespace ProblemSolving.Algorithms.Tests.Geometry;

internal static class GeometryTestHelpers
{
    /// <summary>A random simple polygon, star-shaped around the origin (strictly increasing angles, gaps below π).</summary>
    public static List<Point> RandomStarPolygon(Random random, int range, int count)
    {
        while (true)
        {
            var points = Enumerable.Range(0, count).Select(_ => new Point(random.Next(-range, range + 1), random.Next(-range, range + 1)))
                .Where(p => p.X != 0 || p.Y != 0).ToList();
            Vectors.SortByArgument(points);
            var polygon = new List<Point>();
            foreach (var p in points)
            {
                if (polygon.Count > 0 && Vectors.Cross(polygon[^1], p) == 0 && Vectors.Dot(polygon[^1], p) > 0) continue;
                polygon.Add(p);
            }
            var ok = polygon.Count >= 3;
            for (var i = 0; ok && i < polygon.Count; i++) ok = Vectors.Cross(polygon[i], polygon[(i + 1) % polygon.Count]) > 0;
            if (ok) return polygon;
        }
    }

    /// <summary>−1 outside, 0 boundary, 1 inside: crossing number with exact boundary detection.</summary>
    public static int Locate(IReadOnlyList<Point> polygon, Point p)
    {
        var inside = false;
        for (var i = 0; i < polygon.Count; i++)
        {
            Point a = polygon[i], b = polygon[(i + 1) % polygon.Count];
            if (Segments.OnSegment(p, a, b)) return 0;
            if (a.Y > p.Y == b.Y > p.Y) continue;
            if (Vectors.Cross(a, b, p) > 0 == b.Y > a.Y) inside = !inside;
        }
        return inside ? 1 : -1;
    }
}
