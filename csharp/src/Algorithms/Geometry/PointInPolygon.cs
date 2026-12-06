namespace ProblemSolving.Algorithms.Geometry;

public enum Location
{
    Outside = -1,
    Boundary = 0,
    Inside = 1,
}

public static class PointInPolygon
{
    /// <summary>Crossing number (ray to the right), exact for integers, O(n), any simple polygon.</summary>
    public static Location Locate(IReadOnlyList<Point> polygon, Point p)
    {
        var inside = false;
        for (var i = 0; i < polygon.Count; i++)
        {
            Point a = polygon[i], b = polygon[(i + 1) % polygon.Count];
            if (Segments.OnSegment(p, a, b)) return Location.Boundary;
            if (a.Y > p.Y != b.Y > p.Y && Vectors.Cross(a, b, p) > 0 == b.Y > a.Y) inside = !inside;
        }
        return inside ? Location.Inside : Location.Outside;
    }

    /// <summary>How many times the closed polyline winds counter-clockwise around p (p not on it).</summary>
    public static int WindingNumber(IReadOnlyList<Point> polygon, Point p)
    {
        var winding = 0;
        for (var i = 0; i < polygon.Count; i++)
        {
            Point a = polygon[i], b = polygon[(i + 1) % polygon.Count];
            if (a.Y <= p.Y)
            {
                if (b.Y > p.Y && Vectors.Cross(a, b, p) > 0) winding++;
            }
            else if (b.Y <= p.Y && Vectors.Cross(a, b, p) < 0)
            {
                winding--;
            }
        }
        return winding;
    }
}

/// <summary>O(log n) location in a strictly convex counter-clockwise polygon: binary search the fan around vertex 0.</summary>
public sealed class ConvexPolygonLocator(IReadOnlyList<Point> polygon)
{
    public Location Locate(Point q)
    {
        var p = polygon;
        var n = p.Count;
        if (n == 1) return q == p[0] ? Location.Boundary : Location.Outside;
        if (n == 2) return Segments.OnSegment(q, p[0], p[1]) ? Location.Boundary : Location.Outside;
        var first = Vectors.Cross(p[0], p[1], q);
        var last = Vectors.Cross(p[0], p[n - 1], q);
        if (first == 0) return Segments.OnSegment(q, p[0], p[1]) ? Location.Boundary : Location.Outside;
        if (last == 0) return Segments.OnSegment(q, p[0], p[n - 1]) ? Location.Boundary : Location.Outside;
        if (first < 0 || last > 0) return Location.Outside;
        int low = 1, high = n - 1;
        while (high - low > 1)
        {
            var mid = (low + high) / 2;
            if (Vectors.Cross(p[0], p[mid], q) > 0) low = mid;
            else high = mid;
        }
        var side = Vectors.Cross(p[low], p[low + 1], q);
        return side > 0 ? Location.Inside : side == 0 ? Location.Boundary : Location.Outside;
    }
}
