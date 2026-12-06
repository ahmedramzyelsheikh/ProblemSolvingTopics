namespace ProblemSolving.Algorithms.Geometry;

public static class RotatingCalipers
{
    /// <summary>Farthest pair (diameter): squared distance and one pair. Hull + rotating calipers, O(n log n).</summary>
    public static (long Distance2, Point A, Point B) FarthestPair(IEnumerable<Point> points)
    {
        var hull = ConvexHull.Build(points);
        var h = hull.Count;
        if (h == 1) return (0, hull[0], hull[0]);
        if (h == 2) return (Vectors.Norm2(hull[1] - hull[0]), hull[0], hull[1]);
        var best = (Distance2: -1L, A: hull[0], B: hull[0]);
        void Consider(Point a, Point b)
        {
            var d = Vectors.Norm2(b - a);
            if (d > best.Distance2) best = (d, a, b);
        }
        for (int i = 0, j = 1; i < h; i++)
        {
            var next = (i + 1) % h;
            while (Vectors.Cross(hull[next] - hull[i], hull[(j + 1) % h] - hull[j]) > 0) j = (j + 1) % h;
            Consider(hull[i], hull[j]);
            Consider(hull[next], hull[j]);
        }
        return best;
    }

    /// <summary>Smallest distance between two parallel lines enclosing all points (0 for collinear input).</summary>
    public static double Width(IEnumerable<Point> points)
    {
        var hull = ConvexHull.Build(points);
        var h = hull.Count;
        if (h <= 2) return 0;
        var best = double.MaxValue;
        for (int i = 0, j = 1; i < h; i++)
        {
            var next = (i + 1) % h;
            while (Vectors.Cross(hull[next] - hull[i], hull[(j + 1) % h] - hull[j]) > 0) j = (j + 1) % h;
            best = Math.Min(best, Vectors.Cross(hull[i], hull[next], hull[j]) / Math.Sqrt(Vectors.Norm2(hull[next] - hull[i])));
        }
        return best;
    }
}
