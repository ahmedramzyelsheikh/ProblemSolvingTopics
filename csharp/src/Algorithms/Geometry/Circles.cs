namespace ProblemSolving.Algorithms.Geometry;

public readonly record struct Circle(PointD C, double R)
{
    public bool Contains(PointD p, double eps = 1e-7) => Math.Sqrt(PointD.Dot(p - C, p - C)) <= R + eps;
}

public static class Circles
{
    /// <summary>Intersection of a circle with the line through a and b: 0, 1 (tangent) or 2 points.</summary>
    public static List<PointD> LineIntersection(Circle circle, PointD a, PointD b, double eps = 1e-9)
    {
        var d = b - a;
        var foot = a + d * (PointD.Dot(circle.C - a, d) / PointD.Dot(d, d));
        var h2 = circle.R * circle.R - PointD.Dot(circle.C - foot, circle.C - foot);
        if (h2 < -eps) return [];
        if (h2 <= eps) return [foot];
        var offset = d * (Math.Sqrt(h2) / Math.Sqrt(PointD.Dot(d, d)));
        return [foot - offset, foot + offset];
    }

    /// <summary>Intersection of two circles: 0, 1 (tangent) or 2 points; empty for identical circles.</summary>
    public static List<PointD> CircleIntersection(Circle a, Circle b, double eps = 1e-9)
    {
        var d = b.C - a.C;
        var dist2 = PointD.Dot(d, d);
        if (dist2 < eps) return [];
        var dist = Math.Sqrt(dist2);
        if (dist > a.R + b.R + eps || dist < Math.Abs(a.R - b.R) - eps) return [];
        var x = (dist2 + a.R * a.R - b.R * b.R) / (2 * dist);
        var h2 = a.R * a.R - x * x;
        var center = a.C + d * (x / dist);
        if (h2 <= eps) return [center];
        var offset = new PointD(-d.Y, d.X) * (Math.Sqrt(h2) / dist);
        return [center + offset, center - offset];
    }

    /// <summary>The circle through three non-collinear points, or null.</summary>
    public static Circle? Circumcircle(PointD a, PointD b, PointD c)
    {
        PointD ab = b - a, ac = c - a;
        var denominator = 2 * PointD.Cross(ab, ac);
        if (Math.Abs(denominator) < 1e-12) return null;
        double ab2 = PointD.Dot(ab, ab), ac2 = PointD.Dot(ac, ac);
        var center = a + new PointD((ac.Y * ab2 - ab.Y * ac2) / denominator, (ab.X * ac2 - ac.X * ab2) / denominator);
        return new Circle(center, Math.Sqrt(PointD.Dot(center - a, center - a)));
    }

    /// <summary>Smallest circle containing every point: Welzl's algorithm, expected O(n) after shuffling.</summary>
    public static Circle MinimumEnclosingCircle(IEnumerable<PointD> input, int seed = 12345)
    {
        var points = input.ToArray();
        new Random(seed).Shuffle(points);
        static Circle FromTwo(PointD a, PointD b)
        {
            var center = new PointD((a.X + b.X) / 2, (a.Y + b.Y) / 2);
            return new Circle(center, Math.Sqrt(PointD.Dot(a - center, a - center)));
        }
        var circle = new Circle(points.Length == 0 ? default : points[0], 0);
        for (var i = 1; i < points.Length; i++)
        {
            if (circle.Contains(points[i])) continue;
            circle = new Circle(points[i], 0);
            for (var j = 0; j < i; j++)
            {
                if (circle.Contains(points[j])) continue;
                circle = FromTwo(points[i], points[j]);
                for (var k = 0; k < j; k++)
                {
                    if (circle.Contains(points[k])) continue;
                    if (Circumcircle(points[i], points[j], points[k]) is { } through) circle = through;
                }
            }
        }
        return circle;
    }
}
