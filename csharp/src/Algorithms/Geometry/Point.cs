namespace ProblemSolving.Algorithms.Geometry;

/// <summary>Integer point / vector; with coordinates up to 1e9 cross and dot products fit in 64 bits.</summary>
public readonly record struct Point(long X, long Y) : IComparable<Point>
{
    public static Point operator +(Point a, Point b) => new(a.X + b.X, a.Y + b.Y);

    public static Point operator -(Point a, Point b) => new(a.X - b.X, a.Y - b.Y);

    public static Point operator *(Point a, long k) => new(a.X * k, a.Y * k);

    public int CompareTo(Point other) => X != other.X ? X.CompareTo(other.X) : Y.CompareTo(other.Y);

    public static bool operator <(Point a, Point b) => a.CompareTo(b) < 0;

    public static bool operator >(Point a, Point b) => a.CompareTo(b) > 0;

    public static bool operator <=(Point a, Point b) => a.CompareTo(b) <= 0;

    public static bool operator >=(Point a, Point b) => a.CompareTo(b) >= 0;
}

public static class Vectors
{
    public static long Dot(Point a, Point b) => a.X * b.X + a.Y * b.Y;

    /// <summary>z-component of a × b: positive when b is counter-clockwise from a.</summary>
    public static long Cross(Point a, Point b) => a.X * b.Y - a.Y * b.X;

    /// <summary>Cross(b − a, c − a): twice the signed area of triangle abc.</summary>
    public static long Cross(Point a, Point b, Point c) => Cross(b - a, c - a);

    public static long Norm2(Point a) => Dot(a, a);

    /// <summary>1 if a → b → c turns left, −1 if right, 0 if collinear.</summary>
    public static int Orientation(Point a, Point b, Point c) => Math.Sign(Cross(a, b, c));

    /// <summary>Sorts by atan2(y, x) in (−π, π], the origin counting as 0, exactly (no floating point).</summary>
    public static void SortByArgument(List<Point> points)
    {
        static int Group(Point p) => p.Y < 0 ? 0 : p.Y == 0 && p.X >= 0 ? 1 : p.Y > 0 ? 2 : 3;
        var sorted = points.OrderBy(p => p, Comparer<Point>.Create((a, b) =>
        {
            int ga = Group(a), gb = Group(b);
            if (ga != gb) return ga.CompareTo(gb);
            return -Math.Sign(Cross(a, b));
        })).ToList();
        points.Clear();
        points.AddRange(sorted);
    }

    /// <summary>Distance from p to the infinite line through a and b (a ≠ b).</summary>
    public static double DistanceToLine(Point p, Point a, Point b) => Math.Abs((double)Cross(a, b, p)) / Math.Sqrt(Norm2(b - a));
}
