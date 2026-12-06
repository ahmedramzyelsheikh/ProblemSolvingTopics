namespace ProblemSolving.Algorithms.Geometry;

public static class ClosestPair
{
    /// <summary>
    /// Closest pair of at least two points by divide and conquer, O(n log n): squared distance and one pair.
    /// </summary>
    public static (long Distance2, Point A, Point B) Find(IEnumerable<Point> input)
    {
        var points = input.Order().ToArray();
        var buffer = new Point[points.Length];
        var best = (Distance2: long.MaxValue, A: points[0], B: points[1]);
        void Consider(Point a, Point b)
        {
            var d = Vectors.Norm2(b - a);
            if (d < best.Distance2) best = (d, a, b);
        }
        var byY = Comparer<Point>.Create((a, b) => a.Y.CompareTo(b.Y));

        // Solves points[low, high) and leaves that range sorted by y.
        void Solve(int low, int high)
        {
            if (high - low <= 3)
            {
                for (var i = low; i < high; i++)
                {
                    for (var j = i + 1; j < high; j++) Consider(points[i], points[j]);
                }
                Array.Sort(points, low, high - low, byY);
                return;
            }
            var mid = (low + high) / 2;
            var splitX = points[mid].X;
            Solve(low, mid);
            Solve(mid, high);
            int left = low, right = mid, k = 0;
            while (left < mid || right < high)
            {
                buffer[k++] = right >= high || (left < mid && points[left].Y <= points[right].Y) ? points[left++] : points[right++];
            }
            Array.Copy(buffer, 0, points, low, high - low);
            var strip = 0;
            for (var i = low; i < high; i++)
            {
                var dx = points[i].X - splitX;
                if (dx * dx >= best.Distance2) continue;
                for (var s = strip - 1; s >= 0; s--)
                {
                    var dy = points[i].Y - buffer[s].Y;
                    if (dy * dy >= best.Distance2) break;
                    Consider(points[i], buffer[s]);
                }
                buffer[strip++] = points[i];
            }
        }
        Solve(0, points.Length);
        return best;
    }
}
