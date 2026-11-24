namespace ProblemSolving.Algorithms.Foundations;

public readonly record struct SubarrayResult(long Sum, int Left, int Right);

public static class MaxSubarray
{
    public static long Cubic(IReadOnlyList<long> a)
    {
        RequireNonEmpty(a);
        var best = long.MinValue;
        for (var l = 0; l < a.Count; l++)
        {
            for (var r = l; r < a.Count; r++)
            {
                long sum = 0;
                for (var k = l; k <= r; k++) sum += a[k];
                best = Math.Max(best, sum);
            }
        }
        return best;
    }

    public static long Quadratic(IReadOnlyList<long> a)
    {
        RequireNonEmpty(a);
        var best = long.MinValue;
        for (var l = 0; l < a.Count; l++)
        {
            long sum = 0;
            for (var r = l; r < a.Count; r++)
            {
                sum += a[r];
                best = Math.Max(best, sum);
            }
        }
        return best;
    }

    public static long DivideAndConquer(IReadOnlyList<long> a)
    {
        RequireNonEmpty(a);
        return Solve(a, 0, a.Count - 1);

        static long Solve(IReadOnlyList<long> a, int lo, int hi)
        {
            if (lo == hi) return a[lo];
            var mid = lo + (hi - lo) / 2;
            var left = Solve(a, lo, mid);
            var right = Solve(a, mid + 1, hi);

            var bestSuffix = long.MinValue;
            long sum = 0;
            for (var i = mid; i >= lo; i--)
            {
                sum += a[i];
                bestSuffix = Math.Max(bestSuffix, sum);
            }

            var bestPrefix = long.MinValue;
            sum = 0;
            for (var i = mid + 1; i <= hi; i++)
            {
                sum += a[i];
                bestPrefix = Math.Max(bestPrefix, sum);
            }

            return Math.Max(Math.Max(left, right), bestSuffix + bestPrefix);
        }
    }

    public static long Kadane(IReadOnlyList<long> a)
    {
        RequireNonEmpty(a);
        var current = a[0];
        var best = a[0];
        for (var i = 1; i < a.Count; i++)
        {
            current = Math.Max(a[i], current + a[i]);
            best = Math.Max(best, current);
        }
        return best;
    }

    public static SubarrayResult KadaneRange(IReadOnlyList<long> a)
    {
        RequireNonEmpty(a);
        var current = a[0];
        var start = 0;
        var best = new SubarrayResult(a[0], 0, 0);
        for (var i = 1; i < a.Count; i++)
        {
            if (current < 0)
            {
                current = a[i];
                start = i;
            }
            else
            {
                current += a[i];
            }
            if (current > best.Sum) best = new SubarrayResult(current, start, i);
        }
        return best;
    }

    private static void RequireNonEmpty(IReadOnlyList<long> a)
    {
        if (a.Count == 0) throw new ArgumentException("Array must not be empty.", nameof(a));
    }
}
