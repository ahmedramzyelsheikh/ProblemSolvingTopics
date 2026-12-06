namespace ProblemSolving.Algorithms.Geometry;

public static class ConvexHull
{
    /// <summary>
    /// Andrew's monotone chain, O(n log n): the hull counter-clockwise from the lowest-leftmost point.
    /// keepCollinear = false keeps only corners; true keeps every input point on the boundary.
    /// </summary>
    public static List<Point> Build(IEnumerable<Point> input, bool keepCollinear = false)
    {
        var points = input.Distinct().Order().ToList();
        var n = points.Count;
        if (n <= 2) return points;
        var allCollinear = true;
        for (var i = 2; i < n && allCollinear; i++) allCollinear = Vectors.Cross(points[0], points[1], points[i]) == 0;
        if (allCollinear) return keepCollinear ? points : [points[0], points[^1]];

        bool Bad(Point a, Point b, Point c)
        {
            var turn = Vectors.Cross(a, b, c);
            return keepCollinear ? turn < 0 : turn <= 0;
        }
        var hull = new List<Point>();
        for (var i = 0; i < n; i++)
        {
            while (hull.Count >= 2 && Bad(hull[^2], hull[^1], points[i])) hull.RemoveAt(hull.Count - 1);
            hull.Add(points[i]);
        }
        var lower = hull.Count;
        for (var i = n - 2; i >= 0; i--)
        {
            while (hull.Count > lower && Bad(hull[^2], hull[^1], points[i])) hull.RemoveAt(hull.Count - 1);
            hull.Add(points[i]);
        }
        hull.RemoveAt(hull.Count - 1);
        return hull;
    }
}
