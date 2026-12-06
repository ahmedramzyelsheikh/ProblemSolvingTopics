namespace ProblemSolving.Algorithms.Geometry;

public static class PolygonArea
{
    /// <summary>Shoelace formula: twice the signed area (positive for counter-clockwise order).</summary>
    public static long TwiceSignedArea(IReadOnlyList<Point> polygon)
    {
        long total = 0;
        for (var i = 0; i < polygon.Count; i++) total += Vectors.Cross(polygon[i], polygon[(i + 1) % polygon.Count]);
        return total;
    }

    public static double Area(IReadOnlyList<Point> polygon) => Math.Abs(TwiceSignedArea(polygon)) / 2.0;

    /// <summary>Lattice points on the boundary: every edge (dx, dy) contributes gcd(|dx|, |dy|).</summary>
    public static long BoundaryLatticePoints(IReadOnlyList<Point> polygon)
    {
        long total = 0;
        for (var i = 0; i < polygon.Count; i++)
        {
            var d = polygon[(i + 1) % polygon.Count] - polygon[i];
            total += Gcd(Math.Abs(d.X), Math.Abs(d.Y));
        }
        return total;
    }

    /// <summary>Pick's theorem: A = I + B/2 − 1, so I = (2A − B + 2) / 2.</summary>
    public static long InteriorLatticePoints(IReadOnlyList<Point> polygon) =>
        (Math.Abs(TwiceSignedArea(polygon)) - BoundaryLatticePoints(polygon) + 2) / 2;

    /// <summary>Centroid of a simple polygon with non-zero area.</summary>
    public static (double X, double Y) Centroid(IReadOnlyList<Point> polygon)
    {
        double cx = 0, cy = 0;
        for (var i = 0; i < polygon.Count; i++)
        {
            Point p = polygon[i], q = polygon[(i + 1) % polygon.Count];
            double c = Vectors.Cross(p, q);
            cx += (p.X + q.X) * c;
            cy += (p.Y + q.Y) * c;
        }
        var sixArea = 3.0 * TwiceSignedArea(polygon);
        return (cx / sixArea, cy / sixArea);
    }

    private static long Gcd(long a, long b) => b == 0 ? a : Gcd(b, a % b);
}
