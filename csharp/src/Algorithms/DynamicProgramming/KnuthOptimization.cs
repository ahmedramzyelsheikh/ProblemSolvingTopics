namespace ProblemSolving.Algorithms.DynamicProgramming;

public static class KnuthOptimization
{
    public static long MergePiles(IReadOnlyList<long> piles)
    {
        var n = piles.Count;
        if (n == 0) return 0;
        var prefix = new long[n + 1];
        for (var i = 0; i < n; i++) prefix[i + 1] = prefix[i] + piles[i];
        var cost = new long[n, n];
        var opt = new int[n, n];
        for (var i = 0; i < n; i++) opt[i, i] = i;
        for (var length = 2; length <= n; length++)
            for (var i = 0; i + length <= n; i++)
            {
                var j = i + length - 1;
                var best = long.MaxValue;
                for (var k = opt[i, j - 1]; k <= Math.Min(j - 1, opt[i + 1, j]); k++)
                {
                    var candidate = cost[i, k] + cost[k + 1, j];
                    if (candidate < best)
                    {
                        best = candidate;
                        opt[i, j] = k;
                    }
                }
                cost[i, j] = best + prefix[j + 1] - prefix[i];
            }
        return cost[0, n - 1];
    }

    public static long MinCutCost(long length, IEnumerable<long> cuts)
    {
        var sorted = cuts.Distinct().Order().ToList();
        if (sorted.Any(c => c <= 0 || c >= length)) throw new ArgumentException("Cuts must be strictly inside the stick.", nameof(cuts));
        var points = new List<long> { 0 };
        points.AddRange(sorted);
        points.Add(length);
        var m = points.Count;
        var cost = new long[m, m];
        var opt = new int[m, m];
        for (var i = 0; i + 1 < m; i++) opt[i, i + 1] = i + 1;
        for (var gap = 2; gap < m; gap++)
            for (var i = 0; i + gap < m; i++)
            {
                var j = i + gap;
                var best = long.MaxValue;
                for (var k = Math.Max(i + 1, opt[i, j - 1]); k <= Math.Min(j - 1, opt[i + 1, j]); k++)
                {
                    var candidate = cost[i, k] + cost[k, j];
                    if (candidate < best)
                    {
                        best = candidate;
                        opt[i, j] = k;
                    }
                }
                cost[i, j] = best + points[j] - points[i];
            }
        return cost[0, m - 1];
    }
}
