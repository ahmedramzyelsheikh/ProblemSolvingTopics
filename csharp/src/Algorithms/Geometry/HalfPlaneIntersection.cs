namespace ProblemSolving.Algorithms.Geometry;

public readonly record struct PointD(double X, double Y)
{
    public static PointD operator +(PointD a, PointD b) => new(a.X + b.X, a.Y + b.Y);

    public static PointD operator -(PointD a, PointD b) => new(a.X - b.X, a.Y - b.Y);

    public static PointD operator *(PointD a, double k) => new(a.X * k, a.Y * k);

    public static double Cross(PointD a, PointD b) => a.X * b.Y - a.Y * b.X;

    public static double Dot(PointD a, PointD b) => a.X * b.X + a.Y * b.Y;
}

/// <summary>The half-plane to the left of the directed line through P with direction D.</summary>
public readonly record struct HalfPlane(PointD P, PointD D)
{
    public const double Eps = 1e-9;

    public bool Out(PointD r) => PointD.Cross(D, r - P) < -Eps;

    public double Angle => Math.Atan2(D.Y, D.X);
}

public static class HalfPlaneIntersection
{
    public static PointD LineIntersection(HalfPlane a, HalfPlane b) => a.P + a.D * (PointD.Cross(b.P - a.P, b.D) / PointD.Cross(a.D, b.D));

    /// <summary>
    /// Intersection of half-planes clipped to [−bound, bound]², O(n log n): the convex region counter-clockwise, or empty.
    /// </summary>
    public static List<PointD> Solve(IEnumerable<HalfPlane> input, double bound = 1e9)
    {
        PointD[] corners = [new(-bound, -bound), new(bound, -bound), new(bound, bound), new(-bound, bound)];
        var planes = input.Concat(Enumerable.Range(0, 4).Select(i => new HalfPlane(corners[i], corners[(i + 1) % 4] - corners[i])))
            .OrderBy(h => h.Angle).ToList();
        var dq = new LinkedList<HalfPlane>();
        foreach (var h in planes)
        {
            while (dq.Count > 1 && h.Out(LineIntersection(dq.Last!.Value, dq.Last.Previous!.Value))) dq.RemoveLast();
            while (dq.Count > 1 && h.Out(LineIntersection(dq.First!.Value, dq.First.Next!.Value))) dq.RemoveFirst();
            if (dq.Count > 0 && Math.Abs(PointD.Cross(h.D, dq.Last!.Value.D)) < HalfPlane.Eps)
            {
                if (PointD.Dot(h.D, dq.Last.Value.D) < 0) return [];
                if (h.Out(dq.Last.Value.P)) dq.RemoveLast();
                else continue;
            }
            dq.AddLast(h);
        }
        while (dq.Count > 2 && dq.First!.Value.Out(LineIntersection(dq.Last!.Value, dq.Last.Previous!.Value))) dq.RemoveLast();
        while (dq.Count > 2 && dq.Last!.Value.Out(LineIntersection(dq.First!.Value, dq.First.Next!.Value))) dq.RemoveFirst();
        if (dq.Count < 3) return [];
        var list = dq.ToList();
        var polygon = Enumerable.Range(0, list.Count).Select(i => LineIntersection(list[i], list[(i + 1) % list.Count])).ToList();
        return Area(polygon) < HalfPlane.Eps ? [] : polygon;
    }

    public static double Area(IReadOnlyList<PointD> polygon)
    {
        double twice = 0;
        for (var i = 0; i < polygon.Count; i++) twice += PointD.Cross(polygon[i], polygon[(i + 1) % polygon.Count]);
        return Math.Abs(twice) / 2;
    }
}
