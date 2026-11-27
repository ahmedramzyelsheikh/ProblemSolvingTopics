namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class Lis
{
    public static int Length(IReadOnlyList<long> a, bool strict = true)
    {
        var tails = new List<long>();
        foreach (var x in a)
        {
            int lo = 0, hi = tails.Count;
            while (lo < hi)
            {
                var mid = (lo + hi) / 2;
                if (strict ? tails[mid] < x : tails[mid] <= x) lo = mid + 1;
                else hi = mid;
            }
            if (lo == tails.Count) tails.Add(x);
            else tails[lo] = x;
        }
        return tails.Count;
    }

    public static List<int> Indices(IReadOnlyList<long> a)
    {
        var tailIndex = new List<int>();
        var previous = Enumerable.Repeat(-1, a.Count).ToArray();
        for (var i = 0; i < a.Count; i++)
        {
            int lo = 0, hi = tailIndex.Count;
            while (lo < hi)
            {
                var mid = (lo + hi) / 2;
                if (a[tailIndex[mid]] < a[i]) lo = mid + 1;
                else hi = mid;
            }
            if (lo > 0) previous[i] = tailIndex[lo - 1];
            if (lo == tailIndex.Count) tailIndex.Add(i);
            else tailIndex[lo] = i;
        }
        var result = new List<int>();
        for (var i = tailIndex.Count == 0 ? -1 : tailIndex[^1]; i >= 0; i = previous[i]) result.Add(i);
        result.Reverse();
        return result;
    }

    public static (int Length, long Ways) Count(IReadOnlyList<long> a, long mod)
    {
        var sorted = a.Distinct().Order().ToArray();
        var m = sorted.Length;
        var tree = new (int Length, long Ways)[m + 1];
        (int, long) Combine((int Length, long Ways) into, (int Length, long Ways) from)
        {
            if (from.Length > into.Length) return from;
            if (from.Length == into.Length) return (into.Length, (into.Ways + from.Ways) % mod);
            return into;
        }
        foreach (var x in a)
        {
            var id = Array.BinarySearch(sorted, x);
            (int Length, long Ways) best = (0, 0);
            for (var i = id; i > 0; i -= i & -i) best = Combine(best, tree[i]);
            var here = best.Length == 0 ? (1, 1 % mod) : (best.Length + 1, best.Ways);
            for (var i = id + 1; i <= m; i += i & -i) tree[i] = Combine(tree[i], here);
        }
        (int Length, long Ways) total = (0, 0);
        for (var i = m; i > 0; i -= i & -i) total = Combine(total, tree[i]);
        return total;
    }
}
