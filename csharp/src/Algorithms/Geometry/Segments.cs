namespace ProblemSolving.Algorithms.Geometry;

public static class Segments
{
    /// <summary>Is p on the closed segment ab?</summary>
    public static bool OnSegment(Point p, Point a, Point b) =>
        Vectors.Cross(a, b, p) == 0 && Math.Min(a.X, b.X) <= p.X && p.X <= Math.Max(a.X, b.X) &&
        Math.Min(a.Y, b.Y) <= p.Y && p.Y <= Math.Max(a.Y, b.Y);

    /// <summary>Do the closed segments ab and cd share at least one point? Exact for integers.</summary>
    public static bool Intersect(Point a, Point b, Point c, Point d)
    {
        int o1 = Vectors.Orientation(a, b, c), o2 = Vectors.Orientation(a, b, d);
        int o3 = Vectors.Orientation(c, d, a), o4 = Vectors.Orientation(c, d, b);
        if (o1 * o2 < 0 && o3 * o4 < 0) return true;
        return OnSegment(c, a, b) || OnSegment(d, a, b) || OnSegment(a, c, d) || OnSegment(b, c, d);
    }

    /// <summary>The single intersection point of non-parallel segments ab and cd, or null.</summary>
    public static (double X, double Y)? IntersectionPoint(Point a, Point b, Point c, Point d)
    {
        var denominator = Vectors.Cross(b - a, d - c);
        if (denominator == 0 || !Intersect(a, b, c, d)) return null;
        var t = (double)Vectors.Cross(c - a, d - c) / denominator;
        return (a.X + t * (b.X - a.X), a.Y + t * (b.Y - a.Y));
    }

    /// <summary>The common part of two collinear segments, or null.</summary>
    public static (Point From, Point To)? CollinearOverlap(Point a, Point b, Point c, Point d)
    {
        if (Vectors.Cross(a, b, c) != 0 || Vectors.Cross(a, b, d) != 0 || Vectors.Cross(c, d, a) != 0 || Vectors.Cross(c, d, b) != 0) return null;
        if (b < a) (a, b) = (b, a);
        if (d < c) (c, d) = (d, c);
        var from = a > c ? a : c;
        var to = b < d ? b : d;
        return to < from ? null : (from, to);
    }

    /// <summary>Distance from p to the closed segment ab.</summary>
    public static double DistanceToSegment(Point p, Point a, Point b)
    {
        if (a == b || Vectors.Dot(p - a, b - a) <= 0) return Math.Sqrt(Vectors.Norm2(p - a));
        if (Vectors.Dot(p - b, a - b) <= 0) return Math.Sqrt(Vectors.Norm2(p - b));
        return Vectors.DistanceToLine(p, a, b);
    }

    /// <summary>Distance between the closed segments ab and cd.</summary>
    public static double Distance(Point a, Point b, Point c, Point d) =>
        Intersect(a, b, c, d)
            ? 0
            : Math.Min(Math.Min(DistanceToSegment(a, c, d), DistanceToSegment(b, c, d)), Math.Min(DistanceToSegment(c, a, b), DistanceToSegment(d, a, b)));
}
